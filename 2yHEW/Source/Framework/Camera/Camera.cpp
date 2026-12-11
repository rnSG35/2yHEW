#include "Pch.h"
#include "Camera.h"


#include <numbers>

using namespace DirectX;
namespace
{
	//ズームの最小値()0になると移す範囲が無限大になり、行列が壊れるため
	const float MIN_ZOOM = 0.01f;

	constexpr float DEG_TO_RAD = std::numbers::pi_v<float> / 180.0f;
}

//---------------------------------------------------------
//移す範囲の大きさを設定
//---------------------------------------------------------
void Camera::SetViewSize(float width, float height)
{
	m_viewWidth = width;
	m_viewHeight = height;
}

//---------------------------------------------------------
//ズーム設定
//---------------------------------------------------------
void Camera::SetZoom(float zoom)
{
	m_zoom = std::max(zoom, MIN_ZOOM);
}

Float2 Camera::GetDownDirection() const
{
	//回転0のときの下向き(0,-1)を、カメラの回転と同じだけ回す

	//(0,-1)を角度0だけ反時計回りに回すと(sinΘ,-cosΘ)になる
	//カメラが回っても、子の向きはいつも「画面の下」を指す
	const float radian = m_rotationDegrees * DEG_TO_RAD;
	return Float2(std::sin(radian),-std::cos(radian));
}

//---------------------------------------------------------
//目標へ少しずつ近づける
//---------------------------------------------------------
void Camera::Follow(const Float2& targetPosition, float followRate)
{
	//割合を0~1の範囲にする、1以上にすると通り過ぎる
	const float rate = std::clamp(followRate, 0.0f, 1.0f);

	//「今の位置から目標までの差」の一部だけ進める
	m_position = m_position + (targetPosition - m_position) * rate;
}

DirectX::XMMATRIX Camera::GetViewProjectionMatrix() const
{
	//ビュー行列：カメラの位置と回転を打ち消す
	//
	//1. カメラの位置が原点に来るように、全体を逆向きに動かす
	//2. カメラの回転を打ち消すように、全体を逆向きに回す
	//
	//カメラが反時計回りに回ると、画面に映る物は時計回りに見えるため、
	//角度をマイナスにして回す
	//「移動 → 回転」の順にするのは、カメラの位置(画面の中央)を軸に回すため
	//(逆の順番にすると、ゲームの座標の原点を軸に回ってしまう)
	const XMMATRIX translationMatrix = XMMatrixTranslation(-m_position.x, -m_position.y, 0.0f);

	const XMMATRIX rotationMatrix = XMMatrixRotationZ(-m_rotationDegrees * DEG_TO_RAD);
	
	const XMMATRIX viewMatrix = translationMatrix * rotationMatrix;

	//正射影行列：移す範囲を画面の座標(-1~1)に変換
	const XMMATRIX projectionMatrix = XMMatrixOrthographicLH(
		m_viewWidth / m_zoom,
		m_viewHeight / m_zoom,
		0.0f, 1.0f);

	//先にカメラの位置で動かし、次に画面の範囲へ変換
	return viewMatrix * projectionMatrix;
}
