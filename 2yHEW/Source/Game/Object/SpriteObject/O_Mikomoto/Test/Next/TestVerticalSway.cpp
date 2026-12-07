//TestVerticalSway.cpp
#include "TestVerticalSway.h"
#include "../../../../../Component/C_Mikomoto/Sway/CSwayMove.h"

void TestVerticalSway::OnTestInit()
{
	SetName("TestVerticalSway");

	//上下に、幅60・1フレーム2度の速さで揺れる
	AddComponent<CSwayMove>(eSwayAxis::VERTICAL, 60.0f, 2.0f);
}