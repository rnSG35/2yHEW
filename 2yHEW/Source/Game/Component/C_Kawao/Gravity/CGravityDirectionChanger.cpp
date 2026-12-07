#include "CGravityDirectionChanger.h"

//---------------------------------------------------------
// このオブジェクトが変更する重力方向を設定
//---------------------------------------------------------
void GravityDirectionChanger::SetGravityDirection(
	eGravityDirection gravityDirection)
{
	m_gravityDirection = gravityDirection;
}

//---------------------------------------------------------
// 設定されている重力方向を取得
//---------------------------------------------------------
eGravityDirection
GravityDirectionChanger::GetGravityDirection() const
{
	return m_gravityDirection;
}

//---------------------------------------------------------
// 重力方向を変更
//---------------------------------------------------------
void GravityDirectionChanger::ChangeGravity(
	CGravity& gravity) const
{
	//-----------------------------------------------------
	// このオブジェクトが保持している方向を
	// Gravityクラスへ渡す
	//-----------------------------------------------------
	gravity.SetGravityDirection(
		m_gravityDirection);
	
}