#pragma once
#include "../SpriteObjectBase.h"
#include "../../../Component/k_Gravity/CGravity.h"


class CTransform;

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
	CGravity m_gravity;

	// 重力によって蓄積される速度
	float m_gravityVelocity = 0.0f;

	CTransform* m_pPlayerTransform = nullptr;
};