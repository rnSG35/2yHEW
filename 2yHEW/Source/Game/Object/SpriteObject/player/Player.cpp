#include "Player.h"

#include "../../../../Framework/Input/input.h"

#include "../../../Component/Transform/CTransform.h"
#include "../../../Component/H_Collision/CBoxCollider.h"
#include "../../../Component/H_RigidBody/CRigidBody.h"
//#include "../../../../Framework/Math/MathTypes.h"

#include "../../../../Framework/DebugSystem/DebugLog.h"
#ifdef _DEBUG
#include "../../../../../thirdParty/imgui/include/imgui.h"
#endif

Player::Player()
	: SpriteObjectBase(
		"AppData/Assets/Textures/laser.png")
{}

void Player::OnInit()
{
	//位置
	SetPosition(Float2(500.0f, 0.0f));

	//サイズ
	SetSize(Float2(550.0f, 500.0f));

	//色は画像のまま
	SetColor(COLOR_WHITE);

	// 光なので加算合成
	//SetBlendMode(eSpriteBlendMode::ADDITIVE);
	m_pPlayerTransform = GetComponent<CTransform>().get();

	//押し戻しありの当たり判定
	AddComponent<CBoxCollider>(false);

	//速さと重力で動くようにする
	m_pRigidbody = AddComponent<CRigidBody>().get();
}


namespace
{
	//1回押したときに変わる前後関係(z)の量
	const float DEPTH_STEP = 1.0f;
}

void Player::OnUpdate()
{
	//入力かCTransformが設定されていなければ何もしない。nullptrを触って落ちないようにするため
	if (m_pInput == nullptr || m_pPlayerTransform == nullptr)
	{
		return;
	}

	//imguiの入力欄に文字を打っている間は、キー入力で移動しない
	//WASDで数値を打つと、動いてしまうのを防ぐため
	bool isTypingInImGui = false;
//#ifdef _DEBUG
//	isTypingInImGui = ImGui::GetIO().WantTextInput;
//#endif
	if (!isTypingInImGui)
	{
		if (!isTypingInImGui)
		{
			//左右を押している間、移動する(上下は重力に任せる)
			float moveX = 0.0f;
			if (m_pInput->GetKeyPress(VK_LEFT) || m_pInput->GetKeyPress(VK_A)) { moveX -= m_moveSpeed; }
			if (m_pInput->GetKeyPress(VK_RIGHT) || m_pInput->GetKeyPress(VK_D)) { moveX += m_moveSpeed; }

			m_pPlayerTransform->Translate({ moveX, 0.0f, 0.0f });

			//スペースキーでジャンプ(地面に立っているときだけ飛べる)
			if (m_pRigidbody && m_pInput->GetKeyTrigger(VK_SPACE))
			{
				m_pRigidbody->Jump(m_jumpPower);
			}
		}

//
//#ifdef _DEBUG	//デバッグ用画面
//		ImGui::Begin("GameScene Debug");
//
//		//座標を表示
//		const Float3& currentPosition = m_pPlayerTransform->GetPosition();
//		ImGui::Text("Player X:%.2f Y:%.2f Z:%.2f", currentPosition.x, currentPosition.y, currentPosition.z);
//
//		//テキスト入力で座標を変える
//		Float3 inputPosition = currentPosition;
//		if (ImGui::InputFloat3("Player位置", &inputPosition.x, "%.2f", ImGuiInputTextFlags_EnterReturnsTrue))
//		{
//			m_pPlayerTransform->SetPosition(inputPosition);
//		}
//
//		ImGui::End();
//#endif

	}
}

void Player::OnDraw()
{
#ifdef _DEBUG
	if (m_pPlayerTransform == nullptr || m_pRigidbody == nullptr)
	{
		return;
	}

	ImGui::Begin("GameScene Debug");

	//押し戻しが終わった後の位置
	const Float3& currentPosition = m_pPlayerTransform->GetPosition();
	ImGui::Text("Player X:%.2f Y:%.2f Z:%.2f", currentPosition.x, currentPosition.y, currentPosition.z);

	//地面の上で、Yの速さが0付近・Groundedがtrueなら正常
	const Float2& velocity = m_pRigidbody->GetVelocity();
	ImGui::Text("Velocity X:%.2f Y:%.2f", velocity.x, velocity.y);
	ImGui::Text("Grounded:%s", m_pRigidbody->IsGrounded() ? "true" : "false");

	Float3 inputPosition = currentPosition;
	if (ImGui::InputFloat3("Player位置", &inputPosition.x, "%.2f", ImGuiInputTextFlags_EnterReturnsTrue))
	{
		m_pPlayerTransform->SetPosition(inputPosition);

		//空中に置いたときに、急に速く落ちないように速さを消す
		m_pRigidbody->SetVelocity(FLOAT2_ZERO);
	}

	ImGui::End();
#endif

}

void Player::OnUnInit()
{
	m_pPlayerTransform = nullptr;
}

void Player::OnCollisionEnter(GameObject* pOther)
{
	DebugLogWrite("Playerが何かに当たった");
}