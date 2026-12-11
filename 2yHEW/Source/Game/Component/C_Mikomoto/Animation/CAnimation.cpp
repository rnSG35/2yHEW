#include "Pch.h"
#include "CAnimation.h"

#include "GameObject.h"
#include "SpriteObject/SpriteObjectBase.h"
#include "Application/GameTime.h"
#include <algorithm>
#include <cmath>

#include "DebugSystem/DebugLog.h"
#ifdef _DEBUG
#include "imgui/include/imgui.h"
#endif

//---------------------------------------------------------
//初期化
//---------------------------------------------------------
void CAnimation::Initialize()
{
	//持ち主がSpriteObjectBaseか確認する
	//UVや画像を変えるにはSpriteObjectBaseの関数が必要なため
	//dynamic_castは、違う型ならnullptrを返す
	m_pSprite = dynamic_cast<SpriteObjectBase*>(m_pOwner);

	if (m_pSprite == nullptr)
	{
		DebugLogWrite("CAnimationはSpriteObjectBaseにしか付けられない / CAnimation requires SpriteObjectBase");
	}
}

//---------------------------------------------------------
//共通の画像と分割数
//---------------------------------------------------------
void CAnimation::SetSpriteSheet(int columns, int rows, const std::string& filePath)
{
	if (columns < 1 || rows < 1)
	{
		DebugLogWrite("CAnimationの分割数が1未満 / Sprite sheet division is less than 1");
		return;
	}

	m_sheetColumns = columns;
	m_sheetRows = rows;
	m_sheetFilePath = filePath;
}

//---------------------------------------------------------
//アニメーション登録(共通の設定を使う)
//---------------------------------------------------------
void CAnimation::SetAnimation(const std::string& name, int startFrame, int endFrame, float durationSeconds, bool isLoop)
{
	//SetSpriteSheet()の設定をそのまま使う
	SetAnimation(m_sheetColumns, m_sheetRows, name, startFrame, endFrame,
		durationSeconds, isLoop, m_sheetFilePath);
}

//---------------------------------------------------------
//アニメーション登録(このアニメーションだけの設定)
//---------------------------------------------------------
void CAnimation::SetAnimation(int columns, int rows, const std::string& name, int startFrame, int endFrame, float durationSeconds, bool isLoop, const std::string& filePath)
{
	const sAnimationClip clip = { columns, rows, startFrame, endFrame, durationSeconds, isLoop, filePath };

	//間違った設定は登録しない(再生中に範囲外のコマを使って表示が崩れるのを防ぐため)
	if (!IsValidClip(name, clip))	return;

	//同じ名前があれば上書きする
	m_clips[name] = clip;
}

//---------------------------------------------------------
//設定の確認
//---------------------------------------------------------
bool CAnimation::IsValidClip(const std::string& name, const sAnimationClip& clip) const
{
	if (name.empty())
	{
		DebugLogWrite("CAnimationの名前が空 / Animation name is empty");
		return false;
	}

	if (clip.columns < 1 || clip.rows < 1)
	{
		DebugLogWrite("CAnimationの分割数が1未満 / Sprite sheet division is less than 1");
		return false;
	}

	//コマは0から「横×縦-1」まで
	const int maxFrame = clip.columns * clip.rows - 1;

	if (clip.startFrame < 0 || clip.endFrame > maxFrame || clip.startFrame > clip.endFrame)
	{
		DebugLogWrite("CAnimationのコマの範囲が正しくない / Animation frame range is invalid");
		return false;
	}

	if (clip.durationSeconds <= 0.0f)
	{
		DebugLogWrite("CAnimationの秒数が0以下 / Animation duration must be greater than 0");
		return false;
	}

	return true;
}

//---------------------------------------------------------
//再生
//---------------------------------------------------------
void CAnimation::PlayAnimation(const std::string& name, bool isRestart)
{
	//再生中と同じ名前なら何もしない(毎フレーム呼んでも最初のコマに戻らないようにするため)
	if (!isRestart && name == m_currentName)	return;

	auto clipIterator = m_clips.find(name);

	if (clipIterator == m_clips.end())
	{
		DebugLogWrite("登録されていないアニメーション / Animation not found");
		return;
	}

	m_pCurrentClip = &clipIterator->second;
	m_currentName = name;
	m_elapsedSeconds = 0.0f;
	m_isFinished = false;
	m_currentFrame = m_pCurrentClip->startFrame;

	//このアニメーションの画像に差し替える(空なら元の画像)
	if (m_pSprite)	m_pSprite->ChangeTexture(m_pCurrentClip->filePath);

	//次のUpdate()を待たずに、最初のコマを表示する
	ApplyFrame();
}

//---------------------------------------------------------
//更新
//---------------------------------------------------------
void CAnimation::Update()
{
	//再生していない、または終わっていたら何もしない
	if (m_pCurrentClip == nullptr || m_pSprite == nullptr || m_isFinished)	return;

	const sAnimationClip& clip = *m_pCurrentClip;
	const int frameCount = clip.endFrame - clip.startFrame + 1;

	m_elapsedSeconds += GameTime::GetDeltaTime();

	//1周の時間を超えたとき
	if (m_elapsedSeconds >= clip.durationSeconds)
	{
		if (clip.isLoop)
		{
			//超えた分だけ残して最初に戻る(ちょうど0に戻すと、超えた分だけ遅れるため)
			m_elapsedSeconds = std::fmod(m_elapsedSeconds, clip.durationSeconds);
		}
		else
		{
			//最後のコマで止める
			m_elapsedSeconds = clip.durationSeconds;
			m_isFinished = true;
		}
	}

	//今のコマを求める
	//「経過時間÷1周の時間」で0～1の割合にし、コマ数を掛ける
	//1コマの長さを小数で扱うので、秒数がコマ数で割り切れなくてもずれない
	const float progress = m_elapsedSeconds / clip.durationSeconds;
	int frameIndex = static_cast<int>(progress * static_cast<float>(frameCount));

	//終わった瞬間はprogressが1になり、1つ多くなるので最後のコマに抑える
	frameIndex = std::min(frameIndex, frameCount - 1);

	m_currentFrame = clip.startFrame + frameIndex;

	ApplyFrame();
}

//---------------------------------------------------------
//今のコマのUVを持ち主に渡す
//---------------------------------------------------------
void CAnimation::ApplyFrame()
{
	if (m_pCurrentClip == nullptr || m_pSprite == nullptr)	return;

	const sAnimationClip& clip = *m_pCurrentClip;

	//コマの番号を、列と行に直す
	//横3・縦2なら：番号4 → 列 4%3=1、行 4/3=1
	const int column = m_currentFrame % clip.columns;
	const int row = m_currentFrame / clip.columns;

	//1コマのUVの幅・高さ(横3なら1/3)
	const float cellWidth = 1.0f / static_cast<float>(clip.columns);
	const float cellHeight = 1.0f / static_cast<float>(clip.rows);

	//x:左端 y:上端 z:右端 w:下端
	m_pSprite->SetUVRect(Float4(
		cellWidth * static_cast<float>(column),
		cellHeight * static_cast<float>(row),
		cellWidth * static_cast<float>(column + 1),
		cellHeight * static_cast<float>(row + 1)));
}

//---------------------------------------------------------
//デバッグ用の表示
//---------------------------------------------------------
void CAnimation::OnDebugGui()
{
#ifdef _DEBUG
	ImGui::Text("Animation:%s Frame:%d Finished:%s",
		m_currentName.empty() ? "なし" : m_currentName.c_str(),
		m_currentFrame,
		m_isFinished ? "true" : "false");
#endif
}