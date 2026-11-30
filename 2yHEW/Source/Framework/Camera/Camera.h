#pragma once

#include <DirectXMath.h>
#include <algorithm>
#include "../Math/MathTypes.h"

//2D用のカメラ
class Camera
{
public:
	/// <summary>
	/// 画面に映す範囲の大きさを設定する
	/// </summary>
	/// <param name="width">横幅(ピクセル)</param>
	/// <param name="height">縦幅(ピクセル)</param>
	void SetViewSize(float width, float height);

	/// <summary>
	/// カメラの位置を設定
	/// </summary>
	/// <param name="position">画面の中央に移すゲームの座標</param>
	void SetPosition(const Float2& position) { m_position = position; }

	/// <summary>
	/// カメラの位置を取得
	/// </summary>
	/// <returns>Float2型のm_position</returns>
	const Float2& GetPosition() const { return m_position; }

	/// <summary>
	/// ズームを設定
	/// </summary>
	/// <param name="zoom">1で等倍、2で2倍に拡大、0.5で半分に縮小</param>
	/// <remarks>0以下だと行列が壊れるので、小さな値に制限</remarks>
	void SetZoom(float zoom);

	/// <summary>
	/// ズームを取得
	/// </summary>
	/// <returns>float型のm_zoom</returns>
	float GetZoom() const { return m_zoom; }

	/// <summary>
	/// カメラの回転を設定
	/// </summary>
	/// <param name="degrees">回転の角度(度)。プラスでカメラが反時計回りに回る(画面の中は時計回りになる)</param>
	void SetCameraRotation(float degrees) { m_rotationDegrees = degrees; }

	/// <summary>
	/// カメラの回転を取得
	/// </summary>
	/// <returns>float型の回転の角度(度)</returns>
	float GetCameraRotation() const { return m_rotationDegrees; }

	/// <summary>
	/// 今の回転から、指定した量だけ回す
	/// </summary>
	/// <param name="degrees">回す量(度)</param>
	void RotateCamera(float degrees) { m_rotationDegrees += degrees; }

	/// <summary>
	/// カメラから見た「画面の下」の向きを、ゲームの座標で取得
	/// </summary>
	/// <returns>長さ1の向き。回転0のときは(0,-1)</returns>
	Float2 GetDownDirection() const;

	/// <summary>
	/// 目標の位置に少しずつ近づける
	/// </summary>
	/// <param name="targetPosition">追いかける位置(プレイヤーの位置など)</param>
	/// <param name="followRate">1フレームで近づく割合(0~1)、1ならすぐ追いつき、小さいほどゆっくり追う</param>
	/// <remarks>毎フレーム呼ぶ。すぐ追いつくより、少し遅れて追う方が画面の揺れが少なく見やすいため
	void Follow(const Float2& targetPosition, float followRate);

	/// <summary>
	/// ゲームの座標を画面の座標に変換する行列を取得
	/// </summary>
	/// <returns>ビュー行列(カメラの位置)と正射影行列(移す範囲)をかけ合わせたもの</returns>
	DirectX::XMMATRIX GetViewProjectionMatrix() const;
private:
	Float2 m_position = FLOAT2_ZERO;

	float m_zoom = 1.0f;

	float m_viewWidth = 1280.0f;
	float m_viewHeight = 720.0f;

	//カメラの回転(プラスで反時計回り)
	float m_rotationDegrees = 0.0f;
};