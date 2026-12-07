#pragma once
#include "../../Base/ComponentBase.h"

enum class eSwayAxis
{
    HORIZONTAL,
    VERTICAL
};

class CSwayMove :
    public ComponentBase
{
public:
    /// <summary>
    /// 揺れる動きを作る AddComponent[CSwayMove](eSwayAxis::HORIZONTAL, 100.0f, 3.0f)
    /// </summary>
    /// <param name="axis">揺れる向き</param>
    /// <param name="amplitude">揺れの幅</param>
    /// <param name="speedDegrees">1フレームに進む角度、大きいほど早く揺れる</param>
    CSwayMove(eSwayAxis axis, float amplitude, float speedDegrees);

    /// <summary>
    /// 揺らす
    /// </summary>
    void Update() override;

protected:
    /// <summary>
    /// デバッグ用の表示(持ち主のウィンドウに、今の揺れの量を出す)
    /// </summary>
    void OnDebugGui() override;

private:
    //揺れる向き
    eSwayAxis m_axis;

    //揺れの幅
    float m_amplitude;

    //1フレームに進む速度
    float m_speedDegrees;

    //今の角度、sinに入れて揺れの量を作る
    float m_angleDegrees = 0.0f;


    //前のフレームでずらした量(位置を直接決めず、「前との差」だけ動かすので、重力など別の動きと一緒に使える)
    float m_previousOffset = 0.0f;

};