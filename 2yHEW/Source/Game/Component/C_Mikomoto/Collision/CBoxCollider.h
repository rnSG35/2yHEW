#pragma once
#include "../../Base/ComponentBase.h"

#include "../../../../Framework/Math/MathTypes.h"
#include <unordered_set>

class CBoxCollider :
    public ComponentBase
{
public:
    /// <summary>
    /// 当たり判定を作る
    /// </summary>
    /// <param name="isTrigger">trueなら押し戻さず、OnTriggerで知らせる</param>
    CBoxCollider(bool isTrigger = false) : m_isTrigger(isTrigger) {}

    /// <summary>
    /// CollisionManagerから登録を外す
    /// </summary>
    ~CBoxCollider() override;

    /// <summary>
    /// 大きさの取得とCollisionManagerへの登録
    /// </summary>
    void Initialize() override;

    /// <summary>
    /// 当たり判定の大きさを設定する
    /// </summary>
    /// <param name="size">x:横幅 y:縦幅</param>
    void SetCollisionSize(const Float2& size) { m_collisionSize = size; }

    /// <summary>
    /// 当たり判定の大きさを取得する
    /// </summary>
    /// <returns>Float2型の当たり判定の大きさ</returns>
    const Float2& GetCollisionSize() const { return m_collisionSize; }

    /// <summary>
    /// トリガーかどうかを設定
    /// </summary>
    /// <param name="isTrigger">bool型のトリガー判定</param>
    void SetTrigger(bool isTrigger) { m_isTrigger = isTrigger; }

    /// <summary>
    /// トリガーかどうかを取得する
    /// </summary>
    /// <returns>bool型のトリガー判定</returns>
    bool IsTrigger() const { return m_isTrigger; }


    /// <summary>
    /// 動かないオブジェクトかどうかを設定
    /// </summary>
    /// <param name="isStatic">trueなら、押し戻しの時に動かされない</param>
    void SetStatic(bool isStatic) { m_isStatic = isStatic; }


    /// <summary>
    /// 動かないものかどうかを取得
    /// </summary>
    /// <returns>bool型の動くかどうか判定</returns>
    bool IsStatic() const { return m_isStatic; }

    /// <summary>
    /// 当たり判定の枠を表示するかどうかを設定する
    /// </summary>
    /// <param name="isDebugDraw">bool型の表示するか否か、trueなら枠を描く</param>
    void SetDebugDraw(bool isDebugDraw) { m_isDebugDraw = isDebugDraw; }

    /// <summary>
    /// 当たり判定の枠を表示するかどうかを取得
    /// </summary>
    /// <returns>bool型の表示するかどうかを判定する変数</returns>
    bool IsDebugDraw() const { return m_isDebugDraw; }

    /// <summary>
    /// 当たり判定の枠を描く
    /// </summary>
    void DrawDebug() const;

private:
    //判定・押し戻し・通知はCollisionManagerが行うので、非公開の部分を触れるようにする
    friend class CollisionManager;

    /// <summary>
    /// 判定に使える状態か(持ち主とCTransformがあるか)
    /// </summary>
    /// <returns>判定が可能か判定</returns>
    bool IsActive() const { return m_pOwner != nullptr && IsEnabled(); }

    /// <summary>
    /// 相手と重なっているか調査
    /// </summary>
    /// <param name="other">相手の当たり判定</param>
    /// <param name="overlap">重なっている量(x・y)。押し戻しに使う</param>
    /// <returns>重なっていればtrue</returns>
    bool CheckOverlap(const CBoxCollider& other, Float2& overlap) const;

    /// <summary>
    /// 中心の位置を取得
    /// </summary>
    /// <returns>Float2型の中心座標</returns>
    Float2 GetCollisionCenter() const;

    //当たり判定の大きさ(x:横幅　y:縦幅)
    Float2 m_collisionSize = FLOAT2_ZERO;

    //トリガー、trueなら押し戻さず、OnTriggerで知らせる
    bool m_isTrigger = false;

    //trueなら押し戻しの時に動かされない(床や壁など)
    bool m_isStatic = false;

    //前のフレームで当たっていた相手
    //今のフレームと比べて、Enter・Stay・Exitを見分けるために使う
    //相手複数いても見分けられるように、相手ごとに覚える
    std::unordered_set<CBoxCollider*> m_previousHits;

    //当たり判定の枠を表示するか否か
    //作ったときの値は、CollisionManager::Register()で「すべて表示」の状態に合わせて上書きされる
    bool m_isDebugDraw = false;
};