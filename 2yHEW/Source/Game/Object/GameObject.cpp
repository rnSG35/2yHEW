#include "GameObject.h"
//あとから共通のUpdate()などを追加していく

void GameObject::NotifyCollisioin(eCollisionState state, GameObject* pOther, bool isTrigger)
{
	//状態とトリガーか同課に合わせて、呼ぶ関数を選ぶ

	//GameObjectとComponentBaseは同名の関数を持っているので
	//auto引数で、同じ処理を使えるようにする
	
	auto call = auto& target;

	{
		switch (state)
		{
		case eCollisionState::ENTER:
		{
			isTrigger ? target.OnTriggerEnter(pOther) : target.OnCollisionEnter(pOther);
			break;
		}
		case eCollisionState::STAY:
		{
			isTrigger ? target.OnTriggerStay(pOther) : target.OnCollisionStay(pOther);
			break;
		}
		case eCollisionState::EXIT:
			isTrigger ? target.OnTriggerExit(pOther) : target.OnCollisionExit(pOther);
			break;
		}
	};

	//自分に知らせる
	call(*this);

	//付いているコンポーネントにも知らせる
	//コピーしてから回すのは、通知のなかでAddComponent・RemoveComponentされても配列が変わって落ちないようにするため
	std::vector<std::shared_ptr<ComponentBase>> components = m_components;

	for (const auto& component : components)
	{
		call(*component);
	}
}