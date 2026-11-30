//#include "../../../Framework/Pch.h"
#include "CBoxCollider.h"

#include "CollisionManager.h"
#include "../Transform/CTransform.h"
#include "../..//Object/GameObject.h"
#include "../../../Framework/DebugSystem/DebugLog.h"

//---------------------------------------------------------
//デストラクタ
//---------------------------------------------------------
CBoxCollider::~CBoxCollider()
{
	//消えた当たり判定をCollisionManagerが触って落ちないように、登録を外す
	CollisionManager::GetInstance().UnRegister(this);
}

void CBoxCollider::Initialize()
{
	if (m_pOwner == nullptr)
	{
		return;
	}

	m_pTransform = m_pOwner->GetComponent<CTransform>().get();

	if (m_pTransform == nullptr)
	{
		DebugLogWrite("CBoxColliderを付けたオブジェクトにCTransformが無い / CTransform not found");
	}

	//最初の大きさは、オブジェクトの大きさをそのまま使う
	m_collisionSize = m_pOwner->GetSize();

	CollisionManager::GetInstance().Register(this);
}

//---------------------------------------------------------
//重なっているか調べる
//---------------------------------------------------------
bool CBoxCollider::CheckOverlap(const CBoxCollider & other, Float2 & overlap) const
{
	const Float2 center = GetCollisionCenter();
	const Float2 otherCenter = other.GetCollisionCenter();

	//X・Yそれぞれで「大きさの半分の合計 - 中心同士の距離」を求める
	//両方がプラスなら重なっていて、かつ重なっている量になるので、押し戻しにも使う
	//接しているだけ(0)は、当たっていない扱いにする
	overlap.x = (m_collisionSize.x + other.m_collisionSize.x) * 0.5f - std::fabs(otherCenter.x - center.x);
	overlap.y = (m_collisionSize.y + other.m_collisionSize.y) * 0.5f - std::fabs(otherCenter.y - center.y);

	return overlap.x > 0.0f && overlap.y > 0.0f;
}

//---------------------------------------------------------
// 中心の位置を取得
//---------------------------------------------------------
Float2 CBoxCollider::GetCollisionCenter() const
{
	const Float3& position = m_pTransform->GetPosition();
	return Float2(position.x,position.y);
}
