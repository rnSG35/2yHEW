#pragma once
#include "Base/ComponentBase.h"

#include "Math/MathTypes.h"
#include <DirectXMath.h>

//カメラ本体のコンポーネント
//位置と向きは持ち主のTransformを使う(x,y位置　z向き)
class CCamera : public ComponentBase
{
public:
	/// <summary>
	/// カメラのコンストラクタ
	/// </summary>
	/// <param name="viewWidth">移す範囲の横幅(ピクセル)</param>
	/// <param name="viewHeight">移す範囲の横幅(ピクセル)</param>
	CCamera(float viewWidth, float viewHeight);

	/// <summary>
	/// ズームを設定
	/// </summary>
	/// <param name="zoom">1で等倍、2で2倍、0.5で半分に縮小</param>
	void SetZoom(float zoom);

	/// <summary>
	/// ズームを取得
	/// </summary>
	/// <returns>float型</returns>
	float GetZoom() const { return m_zoom; }

	/// <summary>
	/// カメラの揺れによる一時的なずれを設定
	/// </summary>
	/// <param name="offset">ゆれに適用するオフセット。</param>
	void SetShakeOffset(const Float2& offset) { m_shakeOffset = offset; }

	/// <summary>
	/// カメラから見た「画面の下」の向き(重力の向きに使う)
	/// </summary>
	/// <returns>Float2型</returns>
	Float2 GetDownDirection() const;

	/// <summary>
	/// ゲームの座標を画面の座標に変換する行列を取得
	/// </summary>
	/// <returns>XMMATRIX型</returns>
	DirectX::XMMATRIX GetViewProjectionMatrix() const;
private:
	//移す範囲の大きさ
	float m_viewWidth;
	float m_viewHeight;
	//ズーム(1で等倍)
	float m_zoom = 1.0f;

	//揺れに寄す描画のずれ
	Float2 m_shakeOffset = FLOAT2_ZERO;
};