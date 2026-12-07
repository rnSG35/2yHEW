#include "CollisionManager.h"

#include "CBoxCollider.h"
#include "../../../Object/Transform/Transform.h"
#include "../../C_Mikomoto/Rigidbody/CRigidBody.h"
#include "../../../Object/GameObject.h"

#include <unordered_map>
#include <unordered_set>

#ifdef _DEBUG
#include "../../../../../thirdParty/imgui/include/imgui.h"
#endif

namespace
{
	//押し戻したことを、そのオブジェクトのCRigidbodyに知らせる
	//CRigidbogyが付いていないものでは何もしない
	void NotifyPushOut(CBoxCollider& collider, const Float2& pushDirection)
	{
		std::shared_ptr<CRigidBody> rigidbody = collider.GetOwner()->GetComponent<CRigidBody>();
		if (rigidbody && rigidbody->IsEnabled())
		{
			rigidbody->OnPushOut(pushDirection);
		}
	}
}


//---------------------------------------------------------
//シングルトン取得
//---------------------------------------------------------
CollisionManager& CollisionManager::GetInstance()
{
	static CollisionManager instance;
	return instance;
}

//---------------------------------------------------------
//登録
//---------------------------------------------------------
void CollisionManager::Register(CBoxCollider* pCollider)
{
	//「すべて表示」の設定に合わせて、表示の初期値を決める
	pCollider->SetDebugDraw(m_isDebugDrawDefault);
	m_colliders.push_back(pCollider);
}

void CollisionManager::UnRegister(CBoxCollider* pCollider)
{
	std::erase(m_colliders, pCollider);

	//ほかの当たり判定が「前のフレームで当たっていた相手」として覚えていたら消す
	for (CBoxCollider* pOther : m_colliders)
	{
		pOther->m_previousHits.erase(pCollider);
	}
}


void CollisionManager::CheckCollisions()
{
	//今のフレームで当たっている相手
	std::unordered_map<CBoxCollider*, std::unordered_set<CBoxCollider*>>currentHits;

	//総当たり
	for (size_t i = 0; i < m_colliders.size(); i++)
	{	//i+1から始めるのは、AとB、BとAを２回調べないようにするため
		for (size_t j = i + 1; j < m_colliders.size(); j++)
		{
			CBoxCollider* pColliderA = m_colliders[i];
			CBoxCollider* pColliderB = m_colliders[j];

			if (!pColliderA->IsActive() || !pColliderB->IsActive())
			{
				continue;
			}
			//同じオブジェクトについている当たり判定動詞は調べない
			if (pColliderA->GetOwner() == pColliderB->GetOwner())
			{
				continue;
			}

			Float2 overlap;

			if (!pColliderA->CheckOverlap(*pColliderB, overlap))
			{
				continue;
			}

			currentHits[pColliderA].insert(pColliderB);
			currentHits[pColliderB].insert(pColliderA);

			//どちらもトリガーでなければ押し戻す
			if (!pColliderA->IsTrigger() && !pColliderB->IsTrigger())
			{
				PushOut(*pColliderA, *pColliderB, overlap);
			}

		}
	}

	//前のフレームと比べて、Enter・Stay・Exitを知らせる
	std::vector<CBoxCollider*> colliders = m_colliders;
	for (CBoxCollider* pCollider : colliders)
	{
		if (!pCollider->IsActive())
		{
			continue;
		}
		const std::unordered_set<CBoxCollider*>& nowHits = currentHits[pCollider];
		std::unordered_set<CBoxCollider*>&previousHits = pCollider->m_previousHits;

		//今当たっている相手：前も当たっていればStay、いなければEnter
		for (CBoxCollider* pOther : nowHits)
		{
			const eCollisionState state = previousHits.contains(pOther) ? eCollisionState::STAY : eCollisionState::ENTER;

			//どちらか片方でもトリガーならOnTriggerを呼ぶ
			const bool isTrigger = pCollider->IsTrigger() || pOther->IsTrigger();
			pCollider->GetOwner()->NotifyCollision(state, pOther->GetOwner(), isTrigger);
		}

		//前に当たっていて、今は当たっていない相手:Exit
		for (CBoxCollider* pOther : previousHits)
		{
			if (!nowHits.contains(pOther))
			{
				const bool isTrigger = pCollider->IsTrigger() || pOther->IsTrigger();
				pCollider->GetOwner()->NotifyCollision(eCollisionState::EXIT, pOther->GetOwner(), isTrigger);
			}
		}

		//次のフレームのために、今の相手を覚えておく
		previousHits = nowHits;
	}

}

//---------------------------------------------------------
//全ての当たり判定の表示をまとめて切り替える
//---------------------------------------------------------
void CollisionManager::SetAllDebugDraw(bool isDebugDraw)
{
	//この後に作られる当たり判定の初期値も変える
	m_isDebugDrawDefault = isDebugDraw;

	for (CBoxCollider* pCollider : m_colliders)
	{
		pCollider->SetDebugDraw(isDebugDraw);
	}

}

//---------------------------------------------------------
//全ての当たり判定が表示されているか
//---------------------------------------------------------
bool CollisionManager::IsAllDebugDraw() const
{
	//1つもないときは、全員を調べられないので設定値を返す
	if (m_colliders.empty()) { return m_isDebugDrawDefault; }

	//1つでもオフがあれば「すべて」ではない
	for (const CBoxCollider* pCollider : m_colliders)
	{
		if (!pCollider->IsDebugDraw())	return false;
	}
	return true;
}

//---------------------------------------------------------
//当たり判定の枠をまとめて作る
//---------------------------------------------------------
void CollisionManager::DrawDebug() const
{
	//表示する・しないは、それぞれのDrawDebug()の中で判断する
	for (const CBoxCollider* pCollider : m_colliders)
	{
		pCollider->DrawDebug();
	}
}

//---------------------------------------------------------
//当たり判定のデバッグ画面
//---------------------------------------------------------
void CollisionManager::DrawDebugGui()
{
#ifdef _DEBUG
	//全てのオブジェクトの当たり判定
	bool isAllDebugDraw = IsAllDebugDraw();

	if (ImGui::Checkbox("全てのオブジェクトの当たり判定", &isAllDebugDraw)) { SetAllDebugDraw(isAllDebugDraw); }

	ImGui::Separator();

	//オブジェクトごとの当たり判定
	for (CBoxCollider* pCollider : m_colliders)
	{
		GameObject* pOwner = pCollider->GetOwner();

		if (pOwner == nullptr)	continue;

		const std::string label = pOwner->GetName() + "当たり判定##" + std::to_string(reinterpret_cast<uintptr_t>(pCollider));

		bool isDebugDraw = pCollider->IsDebugDraw();

		if (ImGui::Checkbox(label.c_str(), &isDebugDraw))
		{
			pCollider->SetDebugDraw(isDebugDraw);
		}
	}
#endif
}

//---------------------------------------------------------
//押し戻し
//---------------------------------------------------------
void CollisionManager::PushOut(CBoxCollider& colliderA, CBoxCollider& colliderB, const Float2& overlap)
{
	//どちらも動かないものなら押し戻さない
	if (colliderA.IsStatic() && colliderB.IsStatic())
	{
		return;
	}
	const Float2 centerA = colliderA.GetCollisionCenter();
	const Float2 centerB = colliderB.GetCollisionCenter();

	//重なりが小さい方の軸で押し戻す
	Float3 pushB = FLOAT3_ZERO;

	if (overlap.x < overlap.y)
	{
		pushB.x = (centerB.x >= centerA.x) ? overlap.x : -overlap.x;
	}
	else
	{
		pushB.y = (centerB.y >= centerA.y) ? overlap.y : -overlap.y;
	}

	////動かないものは動かさず、両方動く場合は半分ずつ動かす
	//if (colliderA.IsStatic())
	//{
	//	colliderB.m_pTransform->Translate(pushB);
	//}
	//else if (colliderB.IsStatic())
	//{
	//	colliderA.m_pTransform->Translate(pushB * -1.0f);
	//}
	//else
	//{
	//	colliderB.m_pTransform->Translate(pushB * 0.5f);
	//	colliderA.m_pTransform->Translate(pushB * -0.5f);
	//}

		//Bが押される向き(長さ1)。Aはその反対の向きに押される
	const Float2 pushDirectionB = Float2(pushB.x, pushB.y).Normalized();
	const Float2 pushDirectionA = pushDirectionB * -1.0f;

	//動かないものは動かさず、両方動く場合は半分ずつ動かす
	//動かした方にだけ「押し戻された向き」を知らせる
	if (colliderA.IsStatic())
	{
		colliderB.GetTransform().Translate(pushB);
		NotifyPushOut(colliderB, pushDirectionB);
	}
	else if (colliderB.IsStatic())
	{
		colliderA.GetTransform().Translate(pushB * -1.0f);
		NotifyPushOut(colliderA, pushDirectionA);
	}
	else
	{
		colliderB.GetTransform().Translate(pushB * 0.5f);
		colliderA.GetTransform().Translate(pushB * -0.5f);
		NotifyPushOut(colliderB, pushDirectionB);
		NotifyPushOut(colliderA, pushDirectionA);
	}
}