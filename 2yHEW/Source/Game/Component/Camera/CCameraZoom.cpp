#include "Pch.h"
#include "CCameraZoom.h"

#include "CCamera.h"
#include "GameObject.h"
#include <cmath>

//---------------------------------------------------------
//ズームイン
//---------------------------------------------------------
void CCameraZoom::ZoomIn(float speed, float maxZoom)
{
	//速さの符号を間違えても拡大になるように、絶対値にする　fabs(浮動小数点数や算術型の絶対値を返す関数)
	m_zoomSpeed = std::fabs(speed);
	m_targetZoom = maxZoom;
}

//---------------------------------------------------------
//ズームアウト
//---------------------------------------------------------
void CCameraZoom::ZoomOut(float speed, float minZoom)
{
	m_zoomSpeed = -std::fabs(speed);
	m_targetZoom = minZoom;
}

//---------------------------------------------------------
//ズームを進める
//---------------------------------------------------------
void CCameraZoom::LateUpdate()
{
	if (m_zoomSpeed == 0.0f || m_pOwner == nullptr)	return;

	std::shared_ptr<CCamera> camera = m_pOwner->GetComponent<CCamera>();

	if (!camera) return;

	float zoom = camera->GetZoom() + m_zoomSpeed;

	//目標を通り過ぎたら、目標でぴったり止める
	const bool isReached =
		(m_zoomSpeed > 0.0f && zoom >= m_targetZoom) ||
		(m_zoomSpeed < 0.0f && zoom <= m_targetZoom);

	if (isReached)
	{
		zoom = m_targetZoom;
		m_zoomSpeed = 0.0f;
	}

	camera->SetZoom(zoom);
}