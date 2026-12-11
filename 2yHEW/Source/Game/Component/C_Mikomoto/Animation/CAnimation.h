#pragma once
#include "Base/ComponentBase.h"

#include <string>
#include <unordered_map>

class SpriteObjectBase;

class CAnimation : public ComponentBase
{
public:
	/// <summary>
	/// 持ち主がSpriteObjectBaseか確認して保存
	/// </summary>
	void Initialize() override;

	/// <summary>
	/// 経過時間に合わせてコマを進める
	/// </summary>
	void Update() override;

	/// <summary>
	/// 共通で使う画像と分割数を設定
	/// </summary>
	/// <param name="columns">int型　横の分割数</param>
	/// <param name="rows">int型　縦の分割数</param>
	/// <param name="filePath">string型　画像のパス</param>
	void SetSpriteSheet(int columns, int rows, const std::string& filePath = "");

	/// <summary>
	/// アニメーションを登録する
	/// </summary>
	/// <param name="name">string型　アニメーションの名前</param>
	/// <param name="startFrame">int型　始点のコマの番号</param>
	/// <param name="endFrame">int型　終点のコマの番号</param>
	/// <param name="durationSeconds">float型　1周にかける秒数</param>
	/// <param name="isLoop">bool型　アニメーションを繰り返すかどうか</param>
	void SetAnimation(const std::string& name, int startFrame, int endFrame, float durationSeconds, bool isLoop = true);

	/// <summary>
	/// アニメーションを登録する(画像と分割数を子のアニメーションだけで指定)
	/// </summary>
	/// <param name="columns">int型　横の分割数</param>
	/// <param name="rows">int型　縦の分割数</param>
	/// <param name="name">string型　アニメーションの名前</param>
	/// <param name="startFrame">int型　始点のコマの番号</param>
	/// <param name="endFrame">int型　終点のコマの番号</param>
	/// <param name="durationSeconds">float型　1周に掛ける秒数</param>
	/// <param name="isLoop">bool型　true;繰り返す　false:最後のコマで止まる</param>
	/// <param name="filePath">画像のパス。空ならオブジェクトの元の画像を使う</param>
	void SetAnimation(int columns, int rows, const std::string& name, int startFrame, int endFrame, float durationSeconds, bool isLoop = true, const  std::string& filePath = "");

	/// <summary>
	/// アニメーションを再生
	/// </summary>
	/// <param name="name">SetAnimation()で登録した名前</param>
	/// <param name="isRestart">bool型　true:再生中の名前でも最初からやり直す(連続で何かをする場合[連続で腕を振るとか])</param>
	void PlayAnimation(const std::string& name, bool isRestart = false);

	/// <summary>
	/// オブジェクトが完了状態かどうかを確認します。
	/// </summary>
	/// <returns>完了している場合は true、それ以外の場合は false を返します。</returns>
	bool IsFinished() const { return m_isFinished; }

	/// <summary>
	/// 再生中のアニメーション名を取得する
	/// </summary>
	/// <returns>現在のアニメーション名への const 参照を返します。</returns>
	const std::string& GetCurrentAnimationName() const { return m_currentName; }
protected:
	/// <summary>
	/// デバッグ用の表示(再生中の名前・コマ・終わったか)
	/// </summary>
	void OnDebugGui() override;
private:
	//1つのアニメーションの設定
	struct sAnimationClip
	{
		int columns;            //横の分割数
		int rows;               //縦の分割数
		int startFrame;         //始点のコマ
		int endFrame;           //終点のコマ
		float durationSeconds;  //1周にかかる秒数
		bool isLoop;            //繰り返し
		std::string filePath;   //画像のパス(空なら元画像)
	};


	/// <summary>
	/// 設定が正しいか確認する
	/// </summary>
	/// <param name="name">string型　アニメーションの名前</param>
	/// <param name="clip">sAnimationClip参照型　設定</param>
	/// <returns>bool型　true:正しい</returns>
	bool IsValidClip(const std::string& name, const sAnimationClip& clip) const;

	/// <summary>
	/// 今のコマのUVを持ち主に渡す
	/// </summary>
	void ApplyFrame();

	//持ち主(UVや画像を変えるため、SpriteObjectBaseとして保存)
	SpriteObjectBase* m_pSprite = nullptr;

	//SetSpriteSheet()で決めた共通の設定
	int m_sheetColumns = 1;
	int m_sheetRows = 1;
	std::string m_sheetFilePath;

	//登録したアニメーション(名前で探す)
	std::unordered_map<std::string, sAnimationClip>m_clips;

	//再生中のアニメーション
	//unordered_mapは要素を追加してもほかの要素の場所は変わらないから、ポインタで持ってもおｋ(名前で舞フレーム探しなおさずに済む)
	const sAnimationClip* m_pCurrentClip = nullptr;
	std::string m_currentName;

	//再生を始めてからの経過時間(秒)
	float m_elapsedSeconds = 0.0f;
	//今のコマの番号
	int m_currentFrame = 0;

	//ループしないアニメーションが終わったか
	bool m_isFinished = false;

};