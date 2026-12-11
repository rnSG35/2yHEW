#include "Pch.h"
#include "CGravity.h"
//#include "CGravityDirectionChanger.h"

//---------------------------------------------------------
// コンストラクタ
//---------------------------------------------------------
CGravity::CGravity()
{
	//-----------------------------------------------------
	// 初期状態ではワールド座標の下方向へ
	// 重力がかかるようにする
	//-----------------------------------------------------
	m_gravityDirection =
		eGravityDirection::DOWN;
}

//---------------------------------------------------------
// 重力方向を変更
//---------------------------------------------------------
void CGravity::SetGravityDirection(
	eGravityDirection gravityDirection)
{
	//-----------------------------------------------------
	// オブジェクトから渡された重力方向を保存する
	//-----------------------------------------------------
	m_gravityDirection = gravityDirection;
}

//---------------------------------------------------------
// 現在の重力方向を取得
//---------------------------------------------------------
eGravityDirection CGravity::GetGravityDirection() const
{
	return m_gravityDirection;
}

//---------------------------------------------------------
// 重力の強さを設定
//---------------------------------------------------------
void CGravity::SetGravityPower(float gravityPower)
{
	m_gravityPower = gravityPower;
}

//---------------------------------------------------------
// 重力の強さを取得
//---------------------------------------------------------
float CGravity::GetGravityPower() const
{
	return m_gravityPower;
}

//---------------------------------------------------------
// 重力を速度へ加算
//---------------------------------------------------------
void CGravity::AddGravity(
	Float2& velocity,
	float deltaTime) const
{
	//-----------------------------------------------------
	// 重力方向に応じて、
	// XまたはYの速度を変化させる
	//
	// この計算ではカメラの角度を使用しないため、
	// カメラが回転しても重力方向は変化しない
	//-----------------------------------------------------
	switch (m_gravityDirection)
	{
	case eGravityDirection::UP:

		//-------------------------------------------------
		// ワールド座標の上方向
		//-------------------------------------------------
		velocity.y += m_gravityPower * deltaTime;
		break;

	case eGravityDirection::DOWN:

		//-------------------------------------------------
		// ワールド座標の下方向
		//
		// 初期状態ではここが実行され、
		// Y速度にマイナス値を足し続ける
		//-------------------------------------------------
		velocity.y -= m_gravityPower * deltaTime;
		break;

	case eGravityDirection::LEFT:

		//-------------------------------------------------
		// ワールド座標の左方向
		//-------------------------------------------------
		velocity.x -= m_gravityPower * deltaTime;
		break;

	case eGravityDirection::RIGHT:

		//-------------------------------------------------
		// ワールド座標の右方向
		//-------------------------------------------------
		velocity.x += m_gravityPower * deltaTime;
		break;

	default:

		//-------------------------------------------------
		// 不正な値の場合は何もしない
		//-------------------------------------------------
		break;
	}
}


Float2 CGravity::GetGravityVector() const
{
// 現在設定されている重力方向をワールド座標基準のベクトルに変換する

	switch (m_gravityDirection)
	{
	case eGravityDirection::UP:
		return Float2(0.0f, 1.0f);

	case eGravityDirection::DOWN:
		return Float2(0.0f, -1.0f);

	case eGravityDirection::LEFT:
		return Float2(-1.0f, 0.0f);

	case eGravityDirection::RIGHT:
		return Float2(1.0f, 0.0f);

	default:

		//-------------------------------------------------
		// 想定外の値の場合は、
		// 初期状態と同じDOWNを返す
		//-------------------------------------------------
		return Float2(0.0f, -1.0f);
	}
}