#include "Ground.h"
#include "../../../../Component/C_Mikomoto/Collision/CBoxCollider.h"
#include "../../../../Component/ShowObject/CShowObject.h"

#include "../../../../../Framework/DebugSystem/DebugLog.h"

Ground::Ground() : SpriteObjectBase("AppData/Assets/Textures/ground.png")
{

}

void Ground::OnInit()
{
    SetName("Ground");

	SetSize(Float2(1920.0f, 100.0f));
	SetPosition(Float2(0.0f, -540.0f));

    m_pShowComponent = GetComponent<CShowObject>().get();
    if (m_pShowComponent)
    {
        m_pShowComponent->Show();
    }
    else
    {
        DebugLogWrite("GroundにCShowObjectが付いていない / CShowObject not found in Ground");
    }

	//当たり判定(動かないものとして置く)
	std::shared_ptr<CBoxCollider> collider = AddComponent<CBoxCollider>(false);
	collider->SetStatic(true);
}

void Ground::OnUpdate()
{}

void Ground::OnDraw()
{}
