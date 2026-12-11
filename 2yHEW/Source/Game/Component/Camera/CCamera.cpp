#include "Pch.h"
#include "CCamera.h"

#include "GameObject.h"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace DirectX;
namespace
{
    //ズームの最小値(0になると移す範囲が無限になり、行列が壊れるため)
    const float MIN_ZOOM = 0.01f;

    //度をラジアンに変換するための値
    constexpr float DEG_TO_RAD = std::numbers::pi_v<float> / 180.0f;
}


//---------------------------------------------------------
//コンストラクタ
//---------------------------------------------------------
CCamera::CCamera(float viewWidth, float viewHeight) : m_viewWidth(viewWidth), m_viewHeight(viewHeight)
{}

//---------------------------------------------------------
//ズーム設定
//---------------------------------------------------------
void CCamera::SetZoom(float zoom)
{
    m_zoom = std::max(zoom, MIN_ZOOM);
}

//---------------------------------------------------------
//画面の下の向き
//---------------------------------------------------------
Float2 CCamera::GetDownDirection() const
{
    //回転0の時の下向き(0,-1)を、カメラの回転と同じだけ回す
    const float radian = GetTransform().GetRotation().z * DEG_TO_RAD;
    return Float2(std::sin(radian), -std::cos(radian));
}

//---------------------------------------------------------
//行列を作る
//---------------------------------------------------------
XMMATRIX CCamera::GetViewProjectionMatrix() const
{
    const Float3& position = GetTransform().GetPosition();
    const float rotationDegrees = GetTransform().GetRotation().z;

    //ビュー行列：カメラの位置(+揺れによるずれ)と回転を打ち消す
    const XMMATRIX translationMatrix = XMMatrixTranslation(
        -(position.x + m_shakeOffset.x),
        -(position.y + m_shakeOffset.y),
        0.0f);
    const XMMATRIX rotationMatrix = XMMatrixRotationZ(-rotationDegrees * DEG_TO_RAD);

    //正射影行列：ズームしたら移す範囲を狭くする(拡大)
    const XMMATRIX projectionMatrix = XMMatrixOrthographicLH(
        m_viewWidth / m_zoom,
        m_viewHeight / m_zoom,
        0.0f, 1.0f);

    return translationMatrix * rotationMatrix * projectionMatrix;;
}
