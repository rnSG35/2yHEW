#pragma once
#include "Base/ComponentBase.h"

class CCameraZoom : public ComponentBase
{
public:
	/// <summary>
	/// ズームイン
	/// </summary>
	/// <param name="speed">float型　1フレームで増えるズームの量(例：0.01)</param>
	/// <param name="maxZoom">float型　ここまで拡大したら止まる</param>
	void ZoomIn(float speed, float maxZoom);

	/// <summary>
	/// ズームアウト
	/// </summary>
	/// <param name="speed">float型　1フレームで減るズームの量(例：0.01)</param>
	/// <param name="minZoom">float型　ここまで縮小したら止まる</param>
	void ZoomOut(float speed, float minZoom);

	/// <summary>
	/// ズームを今の大きさで止める
	/// </summary>
	void Stop() { m_zoomSpeed = 0.0f; }

	/// <summary>
	/// ズームを進める(当たり判定の後に呼ばれる)
	/// </summary>
	void LateUpdate() override;

private:
	//1フレームで変わるズームの量(プラスで拡大、マイナスで縮小、0で止まっている)
	float m_zoomSpeed = 0.0f;

	//目標のズーム
	float m_targetZoom = 1.0f;
};