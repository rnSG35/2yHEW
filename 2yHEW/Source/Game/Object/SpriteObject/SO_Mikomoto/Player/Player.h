#pragma once
#include "SpriteObjectBase.h"

class CRigidBody;
class CGravity;
class CAnimation;

class Player : public SpriteObjectBase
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

	void OnDebugGui() override;

	//1フレームの動く量(ピクセル)
	float m_moveSpeed = 4.0f;

	//ジャンプの強さ(ピクセル/フレーム)
	float m_jumpPower = 15.0f;

	//速さとを管理するコンポーネント(外さない前提なので普通のポインタで保存)
	CRigidBody* m_pRigidbody = nullptr;

	//重力を管理するコンポーネント
	CGravity* m_pGravity = nullptr;

	//アニメーションコンポーネント
	CAnimation* m_pPlayerAnimation = nullptr;



};

//テスト
