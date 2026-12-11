#pragma once
#include "Base/ComponentBase.h"

#include <random>

//---------------------------------------------------------
//カメラを揺らすコンポーネント
//
//揺れは時間とともに弱くなり、最後は元の位置に戻る
//---------------------------------------------------------
class CCameraShake : public ComponentBase
{
public:
	/// <summary>
	/// 揺らす
	/// </summary>
	/// <param name="strength">揺れの強さ(ずれる最大のピクセル数)</param>
	/// <param name="durationFrames">揺れる長さ(フレーム数)</param>
	/// <remarks>揺れている途中で呼ぶと、新しい強さで揺れ直す</remarks>
	void Shake(float strength, int durationFrames);

	/// <summary>
	/// 揺れを進める(当たり判定の後に呼ばれる)
	/// </summary>
	void LateUpdate() override;

private:
	//最初の揺れの強さ
	float m_strength = 0.0f;

	//揺れる長さと、残りのフレーム数
	int m_durationFrames = 0;
	int m_remainingFrames = 0;

	//揺れの向きをばらばらにするための乱数
	std::mt19937 m_randomEngine{ std::random_device{}() };
};