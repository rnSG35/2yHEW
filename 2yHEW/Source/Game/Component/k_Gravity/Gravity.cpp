#include "Gravity.h"
#include <cmath>

//---------------------------------------------------------
// 重力の強さを設定
//---------------------------------------------------------
void Gravity::SetGravityPower(float gravityPower)
{
	m_gravityPower = gravityPower;
}

//---------------------------------------------------------
// 重力の強さを取得
//---------------------------------------------------------
float Gravity::GetGravityPower() const
{
	return m_gravityPower;
}

//---------------------------------------------------------
// カメラから見た下方向を取得
//---------------------------------------------------------
Float2 Gravity::GetGravityDirection(float cameraRotation) const
{
	//-----------------------------------------------------
	// カメラの回転角度から、
	// 現在の画面下方向を計算する
	//
	// 0度
	//      ↓
	//
	// 90度
	//      ←
	//
	// 180度
	//      ↑
	//
	// 270度
	//      →
	//-----------------------------------------------------

	Float2 gravityDirection;

	// X方向を計算
	gravityDirection.x = -std::sin(cameraRotation);

	// Y方向を計算
	gravityDirection.y = -std::cos(cameraRotation);

	return gravityDirection;
}

//---------------------------------------------------------
// 重力ベクトルを取得
//---------------------------------------------------------
Float2 Gravity::GetGravity(float cameraRotation) const
{
	//-----------------------------------------------------
	// カメラから見た下方向を取得
	//-----------------------------------------------------
	const Float2 gravityDirection =
		GetGravityDirection(cameraRotation);

	//-----------------------------------------------------
	// 下方向 × 重力の強さ
	//
	// 例：
	// 下方向 (0, -1)
	// 重力     980
	//
	// ↓
	//
	// (0, -980)
	//-----------------------------------------------------
	return gravityDirection * m_gravityPower;
}