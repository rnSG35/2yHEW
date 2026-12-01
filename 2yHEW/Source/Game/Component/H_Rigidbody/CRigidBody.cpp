#include "CRigidBody.h"
#include "../Transform/CTransform.h"
#include "../../Object/GameObject.h"

#include "../../../Framework/DebugSystem/DebugLog.h"

namespace
{
	//内積(2つの向きがどれだけそろっているか)
	//Float2に内積の関数がないので、ここで作る
	float Dot(const Float2& a, const Float2& b)
	{
		return a.x * b.x + a.y * b.y;
	}
}

//---------------------------------------------------------
//初期化
//---------------------------------------------------------
void CRigidBody::Initialize()
{
	if (m_pOwner == nullptr) { return; }

	m_pTransform = m_pOwner->GetComponent<CTransform>().get();
	if (m_pTransform == nullptr)
	{
		DebugLogWrite("CRigidbodyを付けたオブジェクトにCTransformがない / CTransform not found");
	}
}

//---------------------------------------------------------
//更新
//---------------------------------------------------------
void CRigidBody::Update()
{
	//前のフレームの当たり判定の結果を「着地中かどうか」として使う
	//当たり判定はUpdate()のあとに行われるので、1つ前の結果を使えば、OnUpdate()の中でIsGrounded()を正しく使える
	m_isGrounded = m_hasGroundContact;
	m_hasGroundContact = false;

	if (m_pTransform == nullptr) { return; }

	if (m_useGravity)
	{
		const Float2 gravityVector = m_gravity.GetGravityVector();

		//重力の向きに速さを足す
		m_velocity += gravityVector * m_gravity.GetGravityPower();

		//重力の向きの速さだけ上限で止める
		//横の速さまで制限しないように、重力の向きの成分だけを取り出して調べる
		const float fallSpeed = Dot(m_velocity, gravityVector);

		if (fallSpeed > m_maxFallSpeed)
		{
			m_velocity -= gravityVector * (fallSpeed - m_maxFallSpeed);
		}
	}
	//速さの分だけ動かす(当たり判定はこの後にCollisionManagerが行う)
	m_pTransform->Translate({ m_velocity.x,m_velocity.y,0.0f });
}

//---------------------------------------------------------
//重力の向きを変える
//---------------------------------------------------------
void CRigidBody::SetGravityDirection(eGravityDirection direction)
{
	m_gravity.SetGravityDirection(direction);

	//前の向きでたまった速さを消す
	m_velocity = FLOAT2_ZERO;
	m_isGrounded = false;
}

//---------------------------------------------------------
//ジャンプ
//---------------------------------------------------------
void CRigidBody::Jump(float jumpPower)
{
	if (!m_isGrounded) { return; }

	//重力の向きの速さを消してから、反対の向きに速さを与える
	const Float2 gravityVector = m_gravity.GetGravityVector();
	m_velocity -= gravityVector * Dot(m_velocity, gravityVector);
	m_velocity += gravityVector * -jumpPower;

	m_isGrounded = false;
}

//---------------------------------------------------------
//押し戻された場合
//---------------------------------------------------------
void CRigidBody::OnPushOut(const Float2& pushDirection)
{
	//押し戻された向きと反対に進もうとしている速さを消す
	const float speedIntoWall = Dot(m_velocity, pushDirection);

	if (speedIntoWall < 0.0f)
	{
		m_velocity -= pushDirection * speedIntoWall;
	}

	//重力と反対の向きに押し戻された=重力の向きに物がある=地面に立っている
	//横の壁に押し戻されたときは、ここに入らないので着地にならない
	if (Dot(pushDirection, m_gravity.GetGravityVector()) < 0.0f)
	{
		m_hasGroundContact = true;
	}
}