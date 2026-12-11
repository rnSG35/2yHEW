#include "Pch.h"
#include "CSwayMove.h"

#include "GameObject.h"
#include <cmath>
#include <numbers>

#ifdef _DEBUG
#include "imgui/include/imgui.h"
#endif

namespace
{
	//度をラジアンに変換するための値
	constexpr float DEG_TO_RAD = std::numbers::pi_v<float> / 180.0f;
}

//---------------------------------------------------------
//コンストラクタ
//---------------------------------------------------------
CSwayMove::CSwayMove(eSwayAxis axis, float amplitude, float speedDegrees) : m_axis(axis), m_amplitude(amplitude), m_speedDegrees(speedDegrees)
{}

//---------------------------------------------------------
//揺らす
//---------------------------------------------------------
void CSwayMove::Update()
{
	//角度を勧めうr
	m_angleDegrees += m_speedDegrees;

	if (m_angleDegrees >= 360.0f)
	{
		//大きくなり続けると誤差が増える、1周したら戻す
		m_angleDegrees -= 360.0f;
	}

	//今のフレームのずらし量を求める
	//sinは-1 ~ 1を行き来するので、幅をかけると、-幅 ~ +幅を行き来する
	const float offset = std::sin(m_angleDegrees * DEG_TO_RAD) * m_amplitude;

	//前のフレームとの差だけ動かす
	//位置を直接「中心+offset」にすると、重力や押し戻しで動いた分が消えてしまうため、差だけを足して、ほかの動きと重ねられるようにする
	const float moveAmount = offset - m_previousOffset;
	m_previousOffset = offset;

	if (m_axis == eSwayAxis::HORIZONTAL)
	{
		GetTransform().Translate({ moveAmount,0.0f,0.0f });
	}
	else
	{
		GetTransform().Translate({ 0.0f,moveAmount,0.0f });
	}

}

void CSwayMove::OnDebugGui()
{
#ifdef _DEBUG
	ImGui::Text("Sway(%s) offset:%.2f", m_axis == eSwayAxis::HORIZONTAL ? "左右" : "上下", m_previousOffset);
#endif
}

void CSwayMove::OnDisable()
{
	//持ち主がいなければ何もしない
	if (m_pOwner == nullptr)
	{
		return;
	}

	//今ずらしている分だけ逆に動かして、位置を戻す
	if (m_axis == eSwayAxis::HORIZONTAL)
	{
		GetTransform().Translate({ -m_previousOffset,0.0f,0.0f });
	}
	else
	{
		GetTransform().Translate({ 0.0f,-m_previousOffset,0.0f });
	}

	//次に有効にしたとき、中心から揺れ始めるようにする
	m_previousOffset = 0.0f;
	m_angleDegrees = 0.0f;
}