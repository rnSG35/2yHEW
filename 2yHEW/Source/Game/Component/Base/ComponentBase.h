#pragma once
#include <memory>

//全コンポーネントの基底クラス
// GameObjectに付けられる機能の基底
//将来的にCTransform、CMove、CCollider、CAnimationなどをここから派生できるように

//GameObject.hをインクルードすると
//GameObject.h→ComponentBase.h→GameObject.h
//という循環インクルードになるため、名前だけ伝える
//ポインタとして持つなら中身を知らなくても問題ない
class GameObject;
class Transform;

class ComponentBase
{
public:
	/// <summary>
	/// デストラクタ
	/// </summary>
	virtual ~ComponentBase() = default;

	/// <summary>
	/// 初期化、AddComponent()の中でm_pOwnerを設定した後に呼ばれるので、GetTransform()などを使える
	/// </summary>
	virtual void Initialize() {}

	/// <summary>
	/// 更新(有効な時のみ)
	/// </summary>
	virtual void Update() {}

	/// <summary>
	/// 全員のUpdate()と当たり判定が終わった後の更新
	/// </summary>
	virtual void LateUpdate() {}

	/// <summary>
	/// 自分が付いているGameObjectを取得
	/// </summary>
	/// <returns>自分がついているGameObjectのポインタ</returns>
	GameObject* GetOwner() const { return m_pOwner; }


	void SetEnabled(bool isEnabled);

	bool IsEnabled() const { return m_isEnabled; }

protected:
	//有効・無効が切り替わったときに呼ばれる(必要なコンポーネントのみoverrideすること)
	virtual void OnEnable() {}
	virtual void OnDisable() {}

	//当たり判定通知
	//コンポーネントに知らせうrのは「当たったらダメージ」のような処理をコンポーネントにしておけば
	//どのオブジェクトにもつけるだけで使いまわせるため
	//pOther:当たった相手のGameObject
	virtual void OnCollisionEnter(GameObject* pOther) {}
	virtual void OnCollisionStay(GameObject* pOther) {}
	virtual void OnCollisionExit(GameObject* pOther) {}
	//どちらかがトリガーの場合はこちらが呼ばれる
	virtual void OnTriggerEnter(GameObject* pOther) {}
	virtual void OnTriggerStay(GameObject* pOther) {}
	virtual void OnTriggerExit(GameObject* pOther) {}


	virtual int GetUpdateOrder() const;

	/// <summary>
	/// 持ち主のTransformを取得、Initialize()以降で使う(持ち主が決まっていないため、コンストラクタでは使えないことに注意)
	/// </summary>
	/// <returns></returns>
	Transform& GetTransform()const;

	/// <summary>
	/// 同じGameObjectに付いているコンポーネントを取得、見つからなければnullptr
	/// </summary>
	/// <typeparam name="T">class</typeparam>
	/// <returns>同じGameObjectについているコンポーネント</returns>
	template<class T> std::shared_ptr<T> GetComponent() const;


	//自分が付いているGameObject
	//所有しているのはGameObject側なので、解放の責任を持たない普通のポインタ
	//shared_ptrにすると、GameobjectとComponentがお互いを持ち合って解放されなくなるため使わない
	GameObject* m_pOwner = nullptr;


	/// <summary>
	///	デバッグ用の表示(持ち主のウィンドウの中に表示される)、中身は#ifdef _DEBUGで囲むこと
	/// </summary>
	virtual void OnDebugGui() {}

private:
	//有効or無効(無効なら更新と通知を止める)
	bool m_isEnabled = true;

	//m_ownerを設定できるのはGameObjectのみ
	//コンポーネント地震や外部から付け替えができると
	//どこに付いているのかが分からなくなるため
	friend class GameObject;
};

template<class T>
inline std::shared_ptr<T> ComponentBase::GetComponent() const
{
	return std::shared_ptr<T>();
}
