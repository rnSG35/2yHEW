//TestSideSway.cpp
#include "TestSideSway.h"
#include "../../../../../Component/C_Mikomoto/Sway/CSwayMove.h"

void TestSideSway::OnTestInit()
{
	//デバッグ画面で見分けるための名前
	SetName("TestSideSway");

	//左右に、幅100・1フレーム3度の速さで揺れる
	AddComponent<CSwayMove>(eSwayAxis::HORIZONTAL, 100.0f, 3.0f);
}