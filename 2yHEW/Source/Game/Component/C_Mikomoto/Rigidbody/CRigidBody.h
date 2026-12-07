#pragma once
#include "../../Base/ComponentBase.h"
#include "../../C_Kawao/Gravity/CGravity.h"
#include "../../../../Framework/Math/MathTypes.h"

class CRigidBody :
    public ComponentBase
{
public:

    /// <summary>
    /// 重力で速さを増やし、速さの分だけ動かす
    /// </summary>
    void Update() override;

    /// <summary>
    /// 更新の順番(ほかのコンポーネントより先に動かす)
    /// </summary>
    /// <returns>-100</returns>
    int GetUpdateOrder() const override { return -100; }

    /// <summary>
    /// 速さを設定する(ピクセル/フレーム)
    /// </summary>
    /// <param name="velocity">Float2型の速さ</param>
    void SetVelocity(const Float2& velocity) { m_velocity = velocity; }

    /// <summary>
    /// 速さを取得する
    /// </summary>
    /// <returns>Float2型の速さ</returns>
    const Float2& GetVelocity() const { return m_velocity; }

    /// <summary>
    /// 重力を使うかどうかを設定する
    /// </summary>
    /// <param name="useGravity">bool型の重力を使用するか</param>
    void SetUseGravity(bool useGravity) { m_useGravity = useGravity; }

    /// <summary>
    /// 重力の向きを変える
    /// </summary>
    /// <param name="direction">eGravityDirection(列挙)型の重力の向き</param>
    void SetGravityDirection(eGravityDirection direction);

    /// <summary>
    /// 重力を取得する(強さの変更などに使う)
    /// </summary>
    /// <returns></returns>
    CGravity* GetpGravity()
    {
        return m_pGravity;
    }

    /// <summary>
    /// 地面(重力の向きにある物)の上に立っているか
    /// </summary>
    /// <returns>bool型の地面に立っているか判定</returns>
    bool IsGrounded() const { return m_isGrounded; }

    /// <summary>
    /// 重力と反対の向きに飛ぶ
    /// </summary>
    /// <param name="jumpPower">飛ぶ速さ(ピクセル/フレーム)</param>
    void Jump(float jumpPower);

    /// <summary>
    /// 押し戻されたことを知らせる(CollisionManagerが呼ぶ)
    /// </summary>
    /// <param name="pushDirection">押し戻された向き(長さ1)</param>
    void OnPushOut(const Float2& pushDirection);

    /// <summary>
    /// このRigidBodyが使用するCGravityコンポーネントを設定する
    /// </summary>
    /// <param name="pGravity">
    /// 同じGameObjectに追加されたCGravity
    /// </param>
    void SetGravityComponent(CGravity* pGravity)
    {
        m_pGravity = pGravity;
    }

private:
    //速さ(ピクセル/フレーム)
    Float2 m_velocity = FLOAT2_ZERO;
    //このオブジェクトにかかる重力
    CGravity* m_pGravity = nullptr;
    //重力を使うか否か
    bool m_useGravity = true;

    //落ちる速さの上限
    float m_maxFallSpeed = 40.0f;
    //前のフレームの当たり判定で、地面に立っていたか
    bool m_isGrounded = false;
    //このフレームの当たり判定で、地面に押し戻されたか(次のUpdate()でm_isGroundedに移す)
    bool m_hasGroundContact = false;

};