#include "Pch.h"
#include "ComponentBase.h"
#include "GameObject.h"

//---------------------------------------------------------
//有効・無効の切り替え
//---------------------------------------------------------
void ComponentBase::SetEnabled(bool isEnabled)
{
	//同じ状態なら何もしない
	if (m_isEnabled == isEnabled)	return;

	m_isEnabled = isEnabled;

	if (m_isEnabled)
	{
		OnEnable();
	}
	else
	{
		OnDisable();
	}
}

int ComponentBase::GetUpdateOrder() const
{
	return 0;
}

//---------------------------------------------------------
//持ち主のTransformを取得
//---------------------------------------------------------
Transform& ComponentBase::GetTransform() const
{
	// TODO: return ステートメントをここに挿入します
	return m_pOwner->GetTransform();
}
