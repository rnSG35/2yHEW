#pragma once
//コンポーネントを持つ側
#include "Base/ComponentBase.h"
#include "Transform.h"

#include "Math/MathTypes.h"
#include <memory>
#include <vector>
#include <concepts>
#include <utility>
#include <string>

class Input;
class SceneBase;

//当たり判定の状態
enum class eCollisionState
{
	ENTER,//当たり始めた
	STAY,//当たり続けている
	EXIT//離れた
};

//AddComponent<T>()RemoveComponent<T>()GetComponent<T>()はテンプレート関数なので実装もヘッダーに書く
class GameObject
{
public:
	GameObject() = default;
	//派生クラスを削除するとき、virtualでないと派生クラス側のデストラクタが呼ばれないため
	virtual ~GameObject() = default;

	//基底クラスのポインタから呼んでも、派生クラス側の初期化が実行される
	virtual bool Initialize() { return true; }

	//何も上書きしない派生クラスでもコンポーネントだけは動くようにする(当たり判定などのため)
	virtual void Update() { UpdateComponents(); }

	//画像を持たないオブジェクトもあるので、基底では何もしない
	virtual void Draw() {}

	//終了
	virtual void UnInitialize() {}

	/// <summary>
	/// 当たり判定に使う大きさを取得する
	/// </summary>
	/// <returns>x:横幅　y:縦幅、大きさを持たないオブジェクトは(0,0)</returns>
	/// <remarks>画像を持つオブジェクトはSpriteObjectBaseで画像の大きさを返す</remarks>
	virtual Float2 GetSize() const { return FLOAT2_ZERO; }

	/// <summary>
	/// 当たり判定の結果を、自分と自分のコンポーネントに知らせる
	/// </summary>
	/// <param name="state">当たり始めた、当たり続けている、離れた</param>
	/// <param name="pOther">当たった相手</param>
	/// <param name="isTrigger">trueならOnTrigger、fakseならOnCollisionを呼ぶ</param>
	void NotifyCollision(eCollisionState state, GameObject* pOther, bool isTrigger);


	Transform& GetTransform() { return m_transform; }
	const Transform& GetTransform() const { return m_transform; }

	/// <summary>
	/// コンポーネント追加
	/// </summary>
	/// <typeparam name="...Args">追加したいコンポーネント</typeparam>
	/// <typeparam name="T">追加したいコンポーネント</typeparam>
	/// <param name="...args"></param>
	/// <returns></returns>
	template<std::derived_from<ComponentBase> T, class...Args>
	std::shared_ptr<T> AddComponent(Args&&...args)
	{
		//コンポーネント生成
		//受け取った引数をそのままコンストラクタに渡す
		//std::forwardを使うと、Input&を参照のまま渡すことができる
		std::shared_ptr<T> component = std::make_shared<T>(std::forward<Args>(args)...);

		//自分(GameObject)を持ち主として登録
		//Initializeより先に設定するのは、
		//Initializeの中で同じオブジェクトの別コンポーネントを探せるようにするため
		component->m_pOwner = this;

		//GameObjectが管理する
		m_components.push_back(component);

		//更新の順番で並べ替える
		//stable_sortは、順番の値が同じもの同士では、付けた順番を保つので、今までの動きが変わらない
		std::stable_sort(m_components.begin(), m_components.end(), CompareUpdateOrder);

		//コンポーネント初期化
		component->Initialize();

		return component;
	}

	/// <summary>
	/// コンポーネント削除
	/// </summary>
	/// <typeparam name="T">削除したいコンポーネント</typeparam>
	template<std::derived_from<ComponentBase> T>
	void RemoveComponent()
	{
		for (auto componentIterator = m_components.begin();
			componentIterator != m_components.end();)
		{
			//指定された種類のコンポーネントか確認
			if (std::dynamic_pointer_cast<T>(*componentIterator))
			{
				//外す前に持ち主を解除
				//ほかの場所でshared_ptrが残っていた場合に
				//古い持ち主を触ってしまうのを防ぐため
				(*componentIterator)->m_pOwner = nullptr;

				componentIterator = m_components.erase(componentIterator);
				return;
			}
			++componentIterator;
		}
	}

	/// <summary>
	/// コンポーネント取得
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <returns></returns>
	template<std::derived_from<ComponentBase> T>
	std::shared_ptr<T> GetComponent()
	{
		for (const auto& component : m_components)
		{
			std::shared_ptr<T> findComponent =
				std::dynamic_pointer_cast<T>(component);

			if (findComponent)	return findComponent;
		}

		return nullptr;
	}

	/// <summary>
	/// コンポーネント更新
	/// </summary>
	void UpdateComponents()
	{
		for (const auto& component : m_components)
		{
			//無効なコンポーネントは更新しない
			if (component->IsEnabled())
			{
				component->Update();
			}
		}
	}

	/// <summary>
	/// 全員のUpdate()と当たり判定が終わった後の更新
	/// </summary>
	virtual void LateUpdate() { LateUpdateComponents(); }

	/// <summary>
	/// 有効なコンポーネントのLateUpdate()をまとめて呼ぶ
	/// </summary>
	void LateUpdateComponents()
	{
		for (const auto& component : m_components)
		{
			if (component->IsEnabled())
			{
				component->LateUpdate();
			}
		}
	}

	/// <summary>
	/// 名前を設定する
	/// </summary>
	/// <param name="name">string型、デバッグ画面やログで、オブジェクトを見分けるための名前</param>
	void SetName(const std::string& name) { m_name = name; }

	/// <summary>
	/// 名前を取得
	/// </summary>
	/// <returns>string型、m_name</returns>
	const std::string& GetName() const { return m_name; }

	/// <summary>
	/// デバッグGUIの表示状態を設定。
	/// </summary>
	/// <param name="isDebugGuiVisible">bool型、デバッグGUIを表示する場合は true、非表示にする場合は false を指定します。</param>
	void SetDebugGuiVisible(bool isDebugGuiVisible) { m_isDebugGuiVisible = isDebugGuiVisible; }

	/// <summary>
	/// デバッグ用のウィンドウを表示する
	/// </summary>
	void DrawDebugGui();
protected:
	//vector型、登録されたコンポーネントを保持する
	std::vector<std::shared_ptr<ComponentBase>> m_components;

	//入力、シーンが持っているものを指す
	//持ち主はGameManager
	Input* m_pInput = nullptr;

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

	/// <summary>
	/// デバッグ用の表示(派生クラスでoverrideして、ImGuiの処理を書く)ImGui::Begin()/End()は書かなくていい
	/// </summary>
	virtual void OnDebugGui() {}

private:
	//m_pInputを設定できるのはSceneBaseだけ
	friend class SceneBase;


	static bool CompareUpdateOrder(const std::shared_ptr<ComponentBase>& a, const std::shared_ptr<ComponentBase>& b)
	{
		return a->GetUpdateOrder() < b->GetUpdateOrder();
	}

	//位置と回転(すべてのGameObjectが持つ)
	//コンポーネントにしないのは、外されることが無いようにするため
	Transform m_transform;

	//名前
	std::string m_name = "Object";
	//デバッグ用のウィンドウを表示するかどうか
	bool m_isDebugGuiVisible = false;
};

//ComponentBase::GetComponent()の中身
//GameObjectの中身が分かった後でないと書けないため、ここに書く
template<class T>
std::shared_ptr<T> ComponentBase::GetComponent() const
{
	return m_pOwner ? m_pOwner->GetComponent<T>() : nullptr;
}