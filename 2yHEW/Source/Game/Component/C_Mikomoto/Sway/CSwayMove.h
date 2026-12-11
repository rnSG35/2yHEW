#pragma once
#include "Base/ComponentBase.h"

enum class eSwayAxis
{
	HORIZONTAL,
	VERTICAL
};

class CSwayMove : public ComponentBase
{
public:
	/// <summary>
	/// 揺れる動きを作る AddComponent[CSwayMove](eSwayAxis::HORIZONTAL, 100.0f, 3.0f)
	/// </summary>
	/// <param name="axis">揺れる向き</param>
	/// <param name="amplitude">揺れの幅</param>
	/// <param name="speedDegrees">1フレームに進む角度、大きいほど早く揺れる</param>
	CSwayMove(eSwayAxis axis, float amplitude, float speedDegrees);

	/// <summary>
	/// 揺らす
	/// </summary>
	void Update() override;

	/// <summary>
	/// 揺れの幅を変える
	/// </summary>
	/// <param name="amplitude">中心から端までのピクセル数</param>
	void SetAmplitude(float amplitude) { m_amplitude = amplitude; }

	/// <summary>
	/// 揺れの速さを変える
	/// </summary>
	/// <param name="speedDegrees">1フレームに進む角度(度)</param>
	void SetSpeed(float speedDegrees) { m_speedDegrees = speedDegrees; }

	/// <summary>
	/// 揺れの幅を取得する
	/// </summary>
	/// <returns>揺れの幅</returns>
	float GetAmplitude() const { return m_amplitude; }

protected:
	/// <summary>
	/// デバッグ用の表示(持ち主のウィンドウに、今の揺れの量を出す)
	/// </summary>
	void OnDebugGui() override;

	/// <summary>
	/// 向こうになったときにずらした分を戻す
	/// </summary>
	void OnDisable() override;

private:
	//揺れる向き
	eSwayAxis m_axis;

	//揺れの幅
	float m_amplitude;

	//1フレームに進む速度
	float m_speedDegrees;

	//今の角度、sinに入れて揺れの量を作る
	float m_angleDegrees = 0.0f;


	//前のフレームでずらした量(位置を直接決めず、「前との差」だけ動かすので、重力など別の動きと一緒に使える)
	float m_previousOffset = 0.0f;

};