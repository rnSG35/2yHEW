#pragma once
#include "../../../../Framework/Math/MathTypes.h"

#include <vector>

class CBoxCollider;

class CollisionManager
{
public:
	//シングルトン取得
	static CollisionManager& GetInstance();

	/// <summary>
	/// 当たり判定を登録(CBoxCollider::Initialize()から呼ばれる)
	/// </summary>
	/// <param name="pCollider">当たり判定</param>
	void Register(CBoxCollider* pCollider);

	/// <summary>
	/// 当たり判定の登録を外す(CBoxColliderのデストラクタから呼ばれる)
	/// </summary>
	/// <param name="pCollider">当たり判定</param>
	void UnRegister(CBoxCollider* pCollider);

	/// <summary>
	/// 全員の当たり判定・押し戻し・通知を行う
	/// </summary>
	void CheckCollisions();

	/// <summary>
	/// 登録されている当たり判定の一覧を取得
	/// </summary>
	/// <returns>vector、中身はCBoxColliderのポインタ</returns>
	const std::vector<CBoxCollider*>& GetColliders() const { return m_colliders; }


	/// <summary>
	/// 全ての当たり判定の枠を、表示する・しないにまとめて切り替える
	/// </summary>
	/// <param name="isDebugDraw">bool型、trueなら全て表示</param>
	void SetAllDebugDraw(bool isDebugDraw);

	/// <summary>
	/// 全ての当たり判定の枠が表示されているか
	/// </summary>
	/// <returns>全てがオンならtrue</returns>
	bool IsAllDebugDraw() const;

	/// <summary>
	/// 表示がオンの当たり判定の枠をまとめて作る
	/// </summary>
	void DrawDebug() const;

	/// <summary>
	/// 当たり判定のデバッグ画面の中身を描く
	/// </summary>
	void DrawDebugGui();

private:
	CollisionManager() = default;
	~CollisionManager() = default;
	CollisionManager(const CollisionManager&) = delete;
	CollisionManager& operator = (const CollisionManager&) = delete;

	/// <summary>
	/// 重なった二つを押し戻す
	/// </summary>
	/// <param name="colliderA"></param>
	/// <param name="colliderB"></param>
	/// <param name="overlap">重なっている量(CheckOverlapで求めたもの)</param>
	void PushOut(CBoxCollider& colliderA, CBoxCollider& colliderB, const Float2& overlap);

	std::vector<CBoxCollider*>m_colliders;

	//「すべて表示」の設定値
	bool m_isDebugDrawDefault = false;


};