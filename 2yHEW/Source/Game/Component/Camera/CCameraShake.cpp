#include "Pch.h"
#include "CCameraShake.h"

#include "CCamera.h"
#include "GameObject.h"

#include <algorithm>

//---------------------------------------------------------
//揺らす
//---------------------------------------------------------
void CCameraShake::Shake(float strength, int durationFrames)
{
	m_strength = strength;
	m_durationFrames = std::max(durationFrames, 1);	//0で割らないように1以上にする
	m_remainingFrames = m_durationFrames;
}

//---------------------------------------------------------
//揺れを進める
//---------------------------------------------------------
void CCameraShake::LateUpdate()
{
	if (m_pOwner == nullptr)
	{
		return;
	}

	std::shared_ptr<CCamera> camera = m_pOwner->GetComponent<CCamera>();

	if (!camera)
	{
		return;
	}

	//揺れ終わったら、ずれを0に戻す
	if (m_remainingFrames <= 0)
	{
		camera->SetShakeOffset(FLOAT2_ZERO);
		return;
	}

	//---------------------------------------------------------
	//残りのフレームが減るほど弱くする
	//
	//最初は強く、最後は0に近づくので、自然に揺れが収まって見える
	//---------------------------------------------------------
	const float currentStrength =
		m_strength * static_cast<float>(m_remainingFrames) / static_cast<float>(m_durationFrames);

	std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);

	camera->SetShakeOffset(Float2(
		distribution(m_randomEngine) * currentStrength,
		distribution(m_randomEngine) * currentStrength));

	--m_remainingFrames;
}