#pragma once
#include "Base/ComponentBase.h"

#include "Math/MathTypes.h"

//カメラに相手を追わせるコンポーネント

class CCameraFollow : public ComponentBase
{
public:
	/// <summary>
	/// 追う相手を設定
	/// </summary>
	/// <param name="pTarget">GameObject型のポインタ　追う相手</param>
	/// <param name="followRate">float型　1フレームで近づく割合(0~1)</param>
	void SetTarget(GameObject* pTarget, float followRate);

	/// <summary>
	/// 追跡を解除
	/// </summary>
	/// <param name="driftScale">解除後の慣性の強さ</param>
	void Release(float driftScale);

	/// <summary>
	/// 追跡中かどうか
	/// </summary>
	/// <returns>bool型</returns>
	bool IsFollowing() const { return m_pTarget != nullptr; }

	/// <summary>
	/// 追う・流れる処理
	/// </summary>
	void LateUpdate() override;
private:
	//追う相手
	GameObject* m_pTarget = nullptr;
	//1フレームで近づく割合
	float m_followRate = 0.1f;
	//相手の前のフレームの位置
	Float2 m_previousTargetPosition = FLOAT2_ZERO;
	//相手が1フレームで動いた量
	Float2 m_targetVelocity = FLOAT2_ZERO;
	//追跡解除後に流れる速さ
	Float2 m_driftVelocity = FLOAT2_ZERO;
	//追跡を始めた最初のフレームかどうか(前の位置がまだないので、速さを0にするため)
	bool m_isFirstFrame = true;
};