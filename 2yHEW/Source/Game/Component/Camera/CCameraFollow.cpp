#include "Pch.h"
#include "CCameraFollow.h"

#include "GameObject.h"
#include <algorithm>

namespace
{
	//流れる速さが毎フレーム何倍になるか
	const float DRIFT_DECAY = 0.9f;

	//この速さより遅くなったら止める
	const float DRIFT_STOP_SPEED = 0.01f;
}

//---------------------------------------------------------
//追う相手を設定
//---------------------------------------------------------
void CCameraFollow::SetTarget(GameObject* pTarget, float followRate)
{
	m_pTarget = pTarget;
	m_followRate = std::clamp(followRate, 0.0f, 1.0f);

	//前の追跡の流れが残らないようにする
	m_driftVelocity = FLOAT2_ZERO;
	m_isFirstFrame = true;
}

//---------------------------------------------------------
//追跡解除
//---------------------------------------------------------
void CCameraFollow::Release(float driftScale)
{
	//相手が最後に動いていた速さで流れる
	m_driftVelocity = m_targetVelocity * driftScale;
	m_pTarget = nullptr;
}

void CCameraFollow::LateUpdate()
{
	const Float3& cameraPosition = GetTransform().GetPosition();

	//追跡中
	if (m_pTarget)
	{
		const Float3& targetPosition3 = m_pTarget->GetTransform().GetPosition();
		const Float2 targetPosition(targetPosition3.x, targetPosition3.y);

		if (m_isFirstFrame)
		{
			m_previousTargetPosition = targetPosition;
			m_isFirstFrame = false;
		}

		//相手の動いた量を覚えておく(追跡解除の時に流れる向きに使う)
		m_targetVelocity = targetPosition - m_previousTargetPosition;
		m_previousTargetPosition = targetPosition;

		//今の位置から相手までの差の一部だけ近づく
		const Float2 move = (targetPosition - Float2(cameraPosition.x, cameraPosition.y)) * m_followRate;
		GetTransform().Translate({ move.x,move.y,0.0f });
		return;
	}

	//追跡解除後
	if (m_driftVelocity.Length() < DRIFT_STOP_SPEED)
	{
		m_driftVelocity = FLOAT2_ZERO;
		return;
	}

	GetTransform().Translate({ m_driftVelocity.x,m_driftVelocity.y,0.0f });
	m_driftVelocity = m_driftVelocity * DRIFT_DECAY;
}