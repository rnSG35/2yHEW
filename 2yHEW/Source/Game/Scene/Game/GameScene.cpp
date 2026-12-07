#include "GameScene.h"

#include "../../../Framework/Input/input.h"
#include "../../Object/Transform/Transform.h"

#include "../../Component/C_Mikomoto/Collision/CollisionManager.h"
#include "../../Component/C_Mikomoto/Sway/CSwayMove.h"
#include "../../Object/SpriteObject/O_Mikomoto/Test/Next/TestSideSway.h"
#include "../../Object/SpriteObject/O_Mikomoto/Test/Next/TestVerticalSway.h"
#include "../../Object/SpriteObject/O_Mikomoto/Player/Player.h"
#include "../../Object/SpriteObject/O_Mikomoto/Ground/Ground.h"

#include "C_Mikomoto/Collision/CollisionManager.h"
#include "C_Mikomoto/Sway/CSwayMove.h"
#include "O_Mikomoto/Test/Next/TestSideSway.h"
#include "O_Mikomoto/Test/Next/TestVerticalSway.h"
#include "O_Mikomoto/Player/Player.h"
#include "O_Mikomoto/Ground/Ground.h"

//---------------------------------------------------------
//初期化
//---------------------------------------------------------
bool GameScene::Init()
{
	//GameSceneの初期化が通っているか確認
	//DebugLogWrite("GameScene初期化 / GameScene Init");

	//追加した順番に描画される(後の者が手前)
	AddGameObject<Test>(Float2(0.0f,200.0f));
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
	//配列が解放される前に、参照を消しておく
	m_pPlayer = nullptr;
	//オブジェクトの解放は基底クラスに任せる
	SceneBase::UnInit();
}