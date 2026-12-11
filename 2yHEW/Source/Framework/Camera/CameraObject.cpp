#include "Pch.h"
#include "CameraObject.h"

#include "Camera/CCamera.h"
#include "Camera/CCameraFollow.h"
#include "Camera/CCameraZoom.h"
#include "Camera/CCameraShake.h"
#include <cmath>

using namespace DirectX;

//---------------------------------------------------------
//コンストラクタ
//---------------------------------------------------------
CameraObject::CameraObject(float viewWidth, float viewHeight)
{
	SetName("MainCamera");

	//コンストラクタで付けておく
	//シーンがAddGameObject()した直後に、Follow()などをすぐ呼べるようにするため
	//付けた順番にLateUpdate()が呼ばれるので、「追う → ズーム → 揺れ」の順にする
	m_pCamera = AddComponent<CCamera>(viewWidth, viewHeight).get();
	m_pFollow = AddComponent<CCameraFollow>().get();
	m_pZoom = AddComponent<CCameraZoom>().get();
	m_pShake = AddComponent<CCameraShake>().get();
}

void CameraObject::Follow(GameObject* pTarget, float followRate)
{
	m_pFollow->SetTarget(pTarget, followRate);
}

void CameraObject::Unfollow(float driftScale)
{
	m_pFollow->Release(driftScale);
}

void CameraObject::ZoomIn(float speed, float maxZoom)
{
	m_pZoom->ZoomIn(speed, maxZoom);
}

void CameraObject::ZoomOut(float speed, float minZoom)
{
	m_pZoom->ZoomOut(speed, minZoom);
}

//---------------------------------------------------------
//向きを変える
//---------------------------------------------------------
void CameraObject::SetCameraRotation(float degrees)
{
	//370度や-90度が渡されても、0～360の範囲に直す
	float wrappedDegrees = std::fmod(degrees, 360.0f);

	if (wrappedDegrees < 0.0f)
	{
		wrappedDegrees += 360.0f;
	}

	//向きはTransformの回転zで持つ
	GetTransform().SetRotation(0.0f, 0.0f, wrappedDegrees);
}

void CameraObject::Shake(float strength, int durationFrames)
{
	m_pShake->Shake(strength, durationFrames);
}

XMMATRIX CameraObject::GetViewProjectionMatrix() const
{
	return m_pCamera->GetViewProjectionMatrix();
}

Float2 CameraObject::GetDownDirection() const
{
	return m_pCamera->GetDownDirection();
}