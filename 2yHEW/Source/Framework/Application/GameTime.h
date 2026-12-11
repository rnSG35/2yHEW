#pragma once
#pragma once
#include <algorithm>

class GameTime
{
public:
	/// <summary>
	/// 経過時間を設定する(Applicationが舞フレーム1回呼ぶ)
	/// </summary>
	/// <param name="deltaTime">float型　前のフレームからの経過時間(秒)</param>
	static void SetDeltaTime(float deltaTime)
	{
		//大きすぎる値は制限する
		m_deltaTime = std::clamp(deltaTime, 0.0f, MAX_DELTA_TIME);
	}

	/// <summary>
	/// 経過時間を取得
	/// </summary>
	/// <returns>float型　前のフレームからの経過時間</returns>
	static float GetDeltaTime() { return m_deltaTime; }

private:
	//1フレームとして扱う経過時間の上限(秒)
	static constexpr float MAX_DELTA_TIME = 0.1f;
	//前のフレームからの経過時間(秒)
	//inlineを付けると、cppに定義を書かなくていい
	static inline float m_deltaTime = 0.0f;
};