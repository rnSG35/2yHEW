#include "GameObject.h"

#ifdef _DEBUG
#include "../../../thirdParty/imgui/include/imgui.h"
#endif
//あとから共通のUpdate()などを追加していく

void GameObject::NotifyCollision(eCollisionState state, GameObject* pOther, bool isTrigger)
{
	//状態とトリガーか同課に合わせて、呼ぶ関数を選ぶ

	//GameObjectとComponentBaseは同名の関数を持っているので
	//auto引数で、同じ処理を使えるようにする
	//[&](auto& target){ ... } はラムダ式(その場で作る小さな関数)
	//[&]   ：state・pOther・isTriggerを中で使えるようにする
	//auto& ：GameObjectとComponentBaseのどちらでも受け取れるようにする
	//        (両方とも同じ名前の関数を持っているので、同じ処理を使い回せる)
	auto call = [&](auto& target)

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
		//無効なコンポーネントには知らせない
		if (!component->IsEnabled())
		{
			continue;
		}
		call(*component);
	}
}

void GameObject::DrawDebugGui()
{
#ifdef _DEBUG
	if (!m_isDebugGuiVisible) return;

	//「名前##番号」をタイトルにする。##のあとはオブジェクトのアドレスを付けて見分けられるようにしている
	const std::string windowTitle = m_name + "##" + std::to_string(reinterpret_cast<uintptr_t>(this));
	
	if (ImGui::Begin(windowTitle.c_str()))
	{
		//オブジェクト自身の表示
		OnDebugGui();

		//付いているコンポーネントの表示(速さなどを見たいときに使う)
		for (const auto& component : m_components)
		{
			component->OnDebugGui();
		}
	}
	ImGui::End();
#endif
}