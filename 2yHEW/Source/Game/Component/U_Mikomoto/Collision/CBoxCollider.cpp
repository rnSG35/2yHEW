#include "CBoxCollider.h"

#include "CollisionManager.h"
#include "../../../Object/Transform/Transform.h"
#include "../../../Object/GameObject.h"
#include "../../../../Framework/DebugSystem/DebugLog.h"
#include "../../../../Framework/DebugSystem/DebugLineRenderer.h"

namespace
{
	//当たり判定の枠の色、状態ごとに色を変えて、画面をみただけでわかるようにする

	const Float4 DEBUG_COLOR_NORMAL = Float4(0.0f, 1.0f, 0.0f, 1.0f);   //緑　通常
	const Float4 DEBUG_COLOR_TRIGGER = Float4(1.0f, 1.0f, 0.0f, 1.0f);  //黄　トリガー
	const Float4 DEBUG_COLOR_HIT = Float4(1.0f, 0.0f, 0.0f, 1.0f);      //赤　当たっている
	const Float4 DEBUG_COLOR_DISABLED = Float4(0.5f, 0.5f, 0.5f, 1.0f); //灰　無効

}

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

	//最初の大きさは、オブジェクトの大きさをそのまま使う
	m_collisionSize = m_pOwner->GetSize();

	CollisionManager::GetInstance().Register(this);
}

void CBoxCollider::DrawDebug() const
{
	//表示オフ、持ち主がいないときは描かない
	if (!m_isDebugDraw || m_pOwner == nullptr)	return;

	//状態に合わせて色を選ぶ
	//無効->当たっている->トリガー->通常
	Float4 color = DEBUG_COLOR_NORMAL;

	if (!IsEnabled())					color = DEBUG_COLOR_DISABLED;
	else if (!m_previousHits.empty())	color = DEBUG_COLOR_HIT;
	else if (m_isTrigger)				color = DEBUG_COLOR_TRIGGER;

	//当たり判定の中心と大きさで枠を作る
	DebugLineRenderer::GetInstance().AddRect(GetCollisionCenter(), m_collisionSize, color);
}

//---------------------------------------------------------
//重なっているか調べる
//---------------------------------------------------------
bool CBoxCollider::CheckOverlap(const CBoxCollider& other, Float2& overlap) const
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
	const Float3& position = /*m_pTransform->GetPosition()*/GetTransform().GetPosition();
	return Float2(position.x, position.y);
}