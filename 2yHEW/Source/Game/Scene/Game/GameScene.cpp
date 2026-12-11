#include "Pch.h"
#include "GameScene.h"

#include "Input/input.h"
#include "Transform.h"
#include "C_Mikomoto/Collision/CollisionManager.h"
#include "C_Mikomoto/Sway/CSwayMove.h"

#include "Camera/CameraObject.h"
#include "SO_Mikomoto/TestObject/Next/TestSideSway.h"
#include "SO_Mikomoto/TestObject/Next/TestVerticalSway.h"
#include "SO_Mikomoto/Player/Player.h"
#include "SO_Mikomoto/Ground/Ground.h"

//---------------------------------------------------------
//初期化
//---------------------------------------------------------
bool GameScene::Init()
{
	//追加した順番に描画される(後の者が手前)
		//追加した順番に描画される(後の者が手前)
	AddGameObject<TestObject>(Float2(0.0f, 200.0f));
	m_pTestObject = AddGameObject<TestSideSway>(Float2(-400.0f, 200.0f));
	AddGameObject<TestVerticalSway>(Float2(400.0f, 200.0f));
	TestSideSway* pSpecialTest = AddGameObject<TestSideSway>(Float2(0.0f, -100.0f));
	pSpecialTest->AddComponent<CSwayMove>(eSwayAxis::VERTICAL, 50.0f, 6.0f);

	m_pPlayer = AddGameObject<Player>();

	AddGameObject<Ground>();

	m_pMainCamera->Follow(m_pPlayer, 0.1f);

	return InitGameObjects();
}

//---------------------------------------------------------
//更新
//---------------------------------------------------------
void GameScene::Update()
{
	UpdateGameObjects();

	//---------------------------------------------------------
	//カメラの確認用(キーは仮)
	//---------------------------------------------------------
	//1：追跡解除 / 2：追跡再開
	if (m_input.GetKeyTrigger('1')) { m_pMainCamera->Unfollow(2.0f); }
	if (m_input.GetKeyTrigger('2')) { m_pMainCamera->Follow(m_pPlayer, 0.1f); }

	//3：ゆっくりズームイン / 4：ゆっくりズームアウト
	if (m_input.GetKeyTrigger('3')) { m_pMainCamera->ZoomIn(0.01f, 1.25f); }
	if (m_input.GetKeyTrigger('4')) { m_pMainCamera->ZoomOut(0.01f, 0.5f); }

	//5：90度回す / 6：元の向きに戻す
	if (m_input.GetKeyTrigger('5')) { m_pMainCamera->SetCameraRotation(+90.0f); }
	if (m_input.GetKeyTrigger('6')) { m_pMainCamera->SetCameraRotation(0.0f); }
	//7：揺らす(強さ20ピクセル、30フレーム)
	if (m_input.GetKeyTrigger('7')) { m_pMainCamera->Shake(5.0f, 30); }

	if (m_input.GetKeyTrigger('8')) { m_pMainCamera->Follow(m_pTestObject, 0.5f); }

	//エンターキーでタイトルに戻る
	if (m_input.GetKeyTrigger(VK_O))
	{
		ChangeScene(TITLE);
	}

	if (m_pTestObject && m_input.GetKeyTrigger(VK_F))
	{
		std::shared_ptr<CSwayMove> sway = m_pTestObject->GetComponent<CSwayMove>();
	
		if (!sway)
		{
			//まだついていない場合は追加する
			m_pTestObject->AddComponent<CSwayMove>(eSwayAxis::HORIZONTAL, 100.0f, 3.0f);
		}
		else
		{
			//すでについている場合
			sway->SetEnabled(!sway->IsEnabled());
		}
	}

	//F1キーで、すべての当たり判定の表示を切り替える(確認用)
	if (m_input.GetKeyTrigger(VK_F1))
	{
		CollisionManager& collisionManager = CollisionManager::GetInstance();
		collisionManager.SetAllDebugDraw(!collisionManager.IsAllDebugDraw());
	}
}

//---------------------------------------------------------
//描画
//---------------------------------------------------------
void GameScene::Draw()
{
	DrawGameObjects();
}

//---------------------------------------------------------
//終了
//---------------------------------------------------------
void GameScene::UnInit()
{
	//オブジェクトの解放は基底クラスに任せる
	SceneBase::UnInit();
}