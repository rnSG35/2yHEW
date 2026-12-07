#include "TestObject.h"

#include "../../../../../Framework/Input/input.h"

#include "../../../../Component/ShowObject/CShowObject.h"
#include "../../../Transform/Transform.h"
#include "../../../../Component/C_Mikomoto/Collision/CBoxCollider.h"

#include "../../../../../Framework/DebugSystem/DebugLog.h"

#ifdef _DEBUG
#include "../../../../../../thirdParty/imgui/include/imgui.h"
#endif
Test::Test(const Float2& startPosition)
	: SpriteObjectBase("AppData/Assets/Textures/test.png"), m_startPosition(startPosition)
{}

//---------------------------------------------------------
//全種類共通の初期化処理
//---------------------------------------------------------
void Test::OnInit()
{
	SetName("Test");
	SetDebugGuiVisible(true);

	//画面中央から見た表示位置
	SetPosition(m_startPosition);

	//画面に表示する大きさ
	SetSize(Float2(256.0f, 256.0f));

	m_pShowComponent = GetComponent<CShowObject>().get();

	if (m_pShowComponent)	m_pShowComponent->Hide();
	else DebugLogWrite("TestにCShowObjectが付いていない / CShowObject not found in Test");

	//当たり判定(動かないものとして置く)
	std::shared_ptr<CBoxCollider> collider = AddComponent<CBoxCollider>(false);
	collider->SetStatic(true);

	//派生クラスの初期化処理
	OnTestInit();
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
		GetTransform().Rotate(Float3(0.0f, 0.0f, 2.0f));

	}
}

void Test::OnDraw()
{


}

void Test::OnUnInit()
{
	m_pShowComponent = nullptr;
}

void Test::OnDebugGui()
{

#ifdef _DEBUG	//デバッグ用画面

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
#endif
}