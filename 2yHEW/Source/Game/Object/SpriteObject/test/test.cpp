#include "test.h"

#include "../../../../Framework/Input/input.h"

#include "../../../Component/ShowObject/CShowObject.h"
#include "../../../Component/Transform/CTransform.h"
#include "../../../Component/H_Collision/CBoxCollider.h"

#include "../../../../Framework/DebugSystem/DebugLog.h"

#ifdef _DEBUG
#include "../../../../../thirdParty/imgui/include/imgui.h"
#endif
Test::Test()
	: SpriteObjectBase(
		"AppData/Assets/Textures/test.png")
{}

void Test::OnInit()
{
	//画面中央から見た表示位置
	SetPosition(Float2(100.0f, 100.0f));

	//画面に表示する大きさ
	SetSize(Float2(256.0f, 256.0f));

	m_pShowComponent = GetComponent<CShowObject>().get();
	if (m_pShowComponent)
	{
		m_pShowComponent->Hide();
	}
	else
	{
		DebugLogWrite("TestにCShowObjectが付いていない / CShowObject not found in Test");
	}

	if (m_pShowComponent->GetOwner() == this)
	{
		//DebugLogWrite("CShowObjectのm_owner設定成功");
	}

	//当たり判定(動かないものとして置く)
	std::shared_ptr<CBoxCollider> collider = AddComponent<CBoxCollider>(false);
	collider->SetStatic(true);
}

void Test::OnUpdate()
{

	if (m_pInput && m_pInput->GetKeyTrigger(VK_SPACE))
	{
		if (m_pShowComponent)
		{
			m_pShowComponent->Toggle();
		}
	}

	if (m_pInput && m_pInput->GetKeyPress(VK_R))
	{
		std::shared_ptr<CTransform> transform = GetComponent<CTransform>();
		if (transform)
		{
			transform->Rotate(Float3(0.0f, 0.0f, 2.0f));
		}
	}

#ifdef _DEBUG	//デバッグ用画面
	ImGui::Begin("GameScene Debug");

	//フレームレートを表示
	ImGui::Text("FPS:%.2f", ImGui::GetIO().Framerate);

	if (m_pShowComponent)
	{
		//一度コピー
		bool isVisible = m_pShowComponent->IsVisible();

		if (ImGui::Checkbox("test表示オンオフ", &isVisible))
		{
			m_pShowComponent->SetVisible(isVisible);
		}
	}

	ImGui::End();
#endif

}

void Test::OnDraw()
{

}

void Test::OnUnInit()
{
	m_pShowComponent = nullptr;
}