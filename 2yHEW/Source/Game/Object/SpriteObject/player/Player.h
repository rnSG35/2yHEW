#pragma once
#include "../SpriteObjectBase.h"

//#include "../../../Component/k_Gravity/CGravity.h"


class CTransform;
class CRigidBody;

class Player :
	public SpriteObjectBase
{
public:
	Player();
	~Player() override = default;

private:
	void OnInit() override;
	void OnUpdate() override;
	void OnDraw() override;
	void OnUnInit() override;

	void OnCollisionEnter(GameObject* pOther) override;

	//1フレームの動く量(ピクセル)
	float m_moveSpeed = 4.0f;

	//重力関係
	// プレイヤーにかかる重力を管理
	//CGravity m_gravity;

	// 重力によって蓄積される速度
	//float m_gravityVelocity = 0.0f;

	//速さと重力を管理するコンポーネント(外さない前提なので普通のポインタで保存)
	CRigidBody* m_pRigidbody = nullptr;

	//ジャンプの強さ(ピクセル/フレーム)
	float m_jumpPower = 15.0f;

	CTransform* m_pPlayerTransform = nullptr;
};