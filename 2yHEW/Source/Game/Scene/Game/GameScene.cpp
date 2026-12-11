#include "Pch.h"
#include "GameScene.h"

#include "Input/input.h"
#include "Transform.h"

#include "C_Mikomoto/Collision/CollisionManager.h"
#include "C_Mikomoto/Sway/CSwayMove.h"
#include "SO_Mikomoto/TestObject/Next/TestSideSway.h"
#include "SO_Mikomoto/TestObject/Next/TestVerticalSway.h"
#include "SO_Mikomoto/Player/Player.h"
#include "SO_Mikomoto/Ground/Ground.h"
#include "SO_Mikomoto/TestObject/TestObject.h"

//---------------------------------------------------------
//初期化
//---------------------------------------------------------
bool GameScene::Init()
{
	//GameSceneの初期化が通っているか確認
	//DebugLogWrite("GameScene初期化 / GameScene Init");

	//追加した順番に描画される(後の者が手前)
	m_pTestObject = AddGameObject<TestObject>(Float2(0.0f,200.0f));
	AddGameObject<TestSideSway>(Float2(-400.0f, 200.0f));
	AddGameObject<TestVerticalSway>(Float2(400.0f, 200.0f));
	TestSideSway* pSpecialTest = AddGameObject<TestSideSway>(Float2(0.0f, -100.0f));
	pSpecialTest->AddComponent<CSwayMove>(eSwayAxis::VERTICAL, 50.0f, 6.0f);

	m_pPlayer = AddGameObject<Player>();
	AddGameObject<Ground>();
	return InitGameObjects();
}

//---------------------------------------------------------
//更新
//---------------------------------------------------------
void GameScene::Update()
{
	UpdateGameObjects();

	//---------------------------------------------------------
	//カメラにプレイヤーを追わせる
	//
	//0.1は「1フレームで残りの距離の1割だけ近づく」という意味
	//すぐ追いつくより、少し遅れて追う方が画面の動きが滑らかに見える
	//---------------------------------------------------------
	if (m_pPlayer)
	{
			const Float3& playerPosition = m_pPlayer->GetTransform().GetPosition();
			m_camera.Follow(Float2(playerPosition.x, playerPosition.y), 0.1f);
	}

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