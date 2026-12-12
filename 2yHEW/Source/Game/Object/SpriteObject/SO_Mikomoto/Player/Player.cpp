#include "Pch.h"
#include "Player.h"

#include "Input/input.h"

#include "Transform.h"
#include "C_Mikomoto/Collision/CBoxCollider.h"
#include "C_Mikomoto/RigidBody/CRigidBody.h"
#include "C_Mikomoto/Animation/CAnimation.h"
//#include "Math/MathTypes.h"

#include "DebugSystem/DebugLineRenderer.h"
#include "DebugSystem/DebugLog.h"
#ifdef _DEBUG
#include "imgui/include/imgui.h"
#endif

Player::Player()
	: SpriteObjectBase(
		"AppData/Assets/Textures/laser.png")
{}

void Player::OnInit()
{
	//デバッグ画面に表示する名前
	SetName("Player");
	//Playerのウィンドウを表示する
	SetDebugGuiVisible(true);

	//位置
	SetPosition(Float2(500.0f, 0.0f));

	//サイズ
	SetSize(Float2(250.0f, 250.0f));

	//色は画像のまま
	SetColor(COLOR_WHITE);

	// 光なので加算合成
	//SetBlendMode(eSpriteBlendMode::ADDITIVE);

	//押し戻しありの当たり判定
	AddComponent<CBoxCollider>(false);

	//重力コンポーネントを追加
	m_pGravity = AddComponent<CGravity>().get();

	//速さで動くようにする
	m_pRigidbody = AddComponent<CRigidBody>().get();

	//CRigidBodyがPlayerのCGravityを使うように設定
	if (m_pRigidbody != nullptr)
	{
		m_pRigidbody->SetGravityComponent(m_pGravity);
	}

	m_pPlayerAnimation = AddComponent<CAnimation>().get();
	//共通の画像と分割数
	m_pPlayerAnimation->SetSpriteSheet(3, 4);

	m_pPlayerAnimation->SetAnimation("Idle", 0, 2, 0.5f, true);
	m_pPlayerAnimation->SetAnimation("Left", 3, 5, 0.5f, true);
	m_pPlayerAnimation->SetAnimation("Right", 6, 8, 0.5f, true);

	m_pPlayerAnimation->PlayAnimation("Idle");

}


namespace
{
	//1回押したときに変わる前後関係(z)の量
	const float DEPTH_STEP = 1.0f;
}

void Player::OnUpdate()
{
	//入力が設定されていなければ何もしない。nullptrを触って落ちないようにするため
	if (m_pInput == nullptr)
	{
		return;
	}

	//imguiの入力欄に文字を打っている間は、キー入力で移動しない
	//WASDで数値を打つと、動いてしまうのを防ぐため
	bool isTypingInImGui = false;
	if (!isTypingInImGui)
	{
		if (!isTypingInImGui)
		{
			//左右を押している間、移動する(上下は重力に任せる)
			float moveX = 0.0f;
			if (m_pInput->GetKeyPress(VK_LEFT) || m_pInput->GetKeyPress(VK_A))
			{
				moveX -= m_moveSpeed;
				m_pPlayerAnimation->PlayAnimation("Left");
			}
			if (m_pInput->GetKeyPress(VK_RIGHT) || m_pInput->GetKeyPress(VK_D))
			{
				moveX += m_moveSpeed;
				m_pPlayerAnimation->PlayAnimation("Right");
			}

			GetTransform().Translate({ moveX, 0.0f, 0.0f });

			//スペースキーでジャンプ(地面に立っているときだけ飛べる)
			if (m_pRigidbody && m_pInput->GetKeyTrigger(VK_SPACE))
			{
				m_pRigidbody->Jump(m_jumpPower);
			}

			//---------------------------------------------------------
			//奥行きの確認用
			//Q：手前へ(zを小さく)　E：奥へ(zを大きく)
			//
			//押した瞬間に1段ずつ変える(押している間ずっと変わると、
			//どこで入れ替わったか分かりにくいため)
			//---------------------------------------------------------
			if (m_pInput->GetKeyTrigger(VK_Q))
			{
				GetTransform().Translate({ 0.0f, 0.0f, -DEPTH_STEP });
			}

			if (m_pInput->GetKeyTrigger(VK_E))
			{
				GetTransform().Translate({ 0.0f, 0.0f, DEPTH_STEP });
			}

		}
	}
	DebugLineRenderer& debugLine = DebugLineRenderer::GetInstance();
}

void Player::OnDraw()
{}

void Player::OnUnInit()
{
	m_pRigidbody = nullptr;
	m_pGravity = nullptr;
	m_pPlayerAnimation = nullptr;
}

void Player::OnCollisionEnter(GameObject* pOther)
{
	DebugLogWrite("Playerが何かに当たった");
}

void Player::OnDebugGui()
{
#ifdef _DEBUG
	if (m_pRigidbody == nullptr)
	{
		return;
	}

	//押し戻しが終わった後の位置
	const Float3& currentPosition = GetTransform().GetPosition();
	ImGui::Text("Player X:%.2f Y:%.2f Z:%.2f", currentPosition.x, currentPosition.y, currentPosition.z);

	//地面の上で、Yの速さが0付近・Groundedがtrueなら正常
	const Float2& velocity = m_pRigidbody->GetVelocity();
	ImGui::Text("Velocity X:%.2f Y:%.2f", velocity.x, velocity.y);
	ImGui::Text("Grounded:%s", m_pRigidbody->IsGrounded() ? "true" : "false");

	Float3 inputPosition = currentPosition;
	if (ImGui::InputFloat3("Player位置", &inputPosition.x, "%.2f", ImGuiInputTextFlags_EnterReturnsTrue))
	{
		/*m_pPlayerTransform->*/GetTransform().SetPosition(inputPosition);

		//空中に置いたときに、急に速く落ちないように速さを消す
		m_pRigidbody->SetVelocity(FLOAT2_ZERO);
	}
#endif
}