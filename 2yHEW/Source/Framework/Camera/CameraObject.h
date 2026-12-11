#pragma once
#include "GameObject.h"

#include "Math/MathTypes.h"
#include <DirectXMath.h>

class CCamera;
class CCameraFollow;
class CCameraZoom;
class CCameraShake;

//---------------------------------------------------------
//カメラのオブジェクト
//
//機能はコンポーネントに分け、シーンからはこのクラスの関数だけを呼ぶ
//(どのコンポーネントが何をしているか、シーン側は知らなくてよい)
//---------------------------------------------------------
class CameraObject : public GameObject
{
public:
	/// <summary>
	/// カメラを作る
	/// </summary>
	/// <param name="viewWidth">float型　映す範囲の横幅</param>
	/// <param name="viewHeight">float型　映す範囲の縦幅</param>
	CameraObject(float viewWidth, float viewHeight);

	/// <summary>
	/// 追跡する
	/// </summary>
	/// <param name="pTarget">GameObject型のポインタ　追う相手</param>
	/// <param name="followRate">float型　1フレームで近づく割合(0～1)。小さいほどゆっくり追う</param>
	void Follow(GameObject* pTarget, float followRate = 0.1f);

	/// <summary>
	/// 追跡を解除する
	/// </summary>
	/// <param name="driftScale">float型　流れる強さ(0なら流れずに止まる)</param>
	void Unfollow(float driftScale = 1.0f);

	/// <summary>
	/// ズームイン
	/// </summary>
	/// <param name="speed">float型　1フレームで増えるズームの量(例：0.01)</param>
	/// <param name="maxZoom">float型　ここまで拡大したら止まる</param>
	void ZoomIn(float speed, float maxZoom = 2.0f);

	/// <summary>
	/// ズームアウト
	/// </summary>
	/// <param name="speed">float型　1フレームで減るズームの量(例：0.01)</param>
	/// <param name="minZoom">float型　ここまで縮小したら止まる</param>
	void ZoomOut(float speed, float minZoom = 0.5f);

	/// <summary>
	/// カメラの向きを変える
	/// </summary>
	/// <param name="degrees">float型　0～360の角度(度)。プラスでカメラが反時計回りに回る。範囲外の値は0～360に直す</param>
	void SetCameraRotation(float degrees);

	/// <summary>
	/// 揺らす
	/// </summary>
	/// <param name="strength">float型　揺れの強さ(ずれる最大のピクセル数)</param>
	/// <param name="durationFrames">int型　揺れる長さ(フレーム数)</param>
	void Shake(float strength, int durationFrames = 30);


	/// <summary>
	/// 描画用の行列を取得する
	/// </summary>
	/// <returns>XMMATRIX型</returns>
	DirectX::XMMATRIX GetViewProjectionMatrix() const;

	/// <summary>
	/// 画面の下の向きを取得する(重力の向きに使う)
	/// </summary>
	/// <returns>Float2型</returns>
	Float2 GetDownDirection() const;

private:
	//付けたコンポーネント(外さない前提なので、探し直さず保存して使い回す)
	CCamera* m_pCamera = nullptr;
	CCameraFollow* m_pFollow = nullptr;
	CCameraZoom* m_pZoom = nullptr;
	CCameraShake* m_pShake = nullptr;
};