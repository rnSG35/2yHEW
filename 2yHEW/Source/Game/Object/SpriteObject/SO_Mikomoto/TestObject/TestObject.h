#pragma once
#include "SpriteObjectBase.h"

class CShowObject;

class TestObject : public SpriteObjectBase
{
public:
	TestObject(const Float2& startPosition);
	~TestObject() override = default;

protected:
	/// <summary>
	/// 派生クラスが「その種類の物」を足すための関数
	/// </summary>
	virtual void OnTestInit() {}

private:
	void OnInit() override;
	void OnUpdate() override;
	void OnDraw() override;
	void OnUnInit() override;

	void OnDebugGui() override;

private:
	//コンストラクタで使用する初期位置
	Float2 m_startPosition;

	CShowObject* m_pShowComponent = nullptr;
};