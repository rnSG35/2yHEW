//TestVerticalSway.h
#pragma once
#include "../TestObject.h"
//---------------------------------------------------------
//上下に揺れるTest
//---------------------------------------------------------
class TestVerticalSway : public TestObject
{
public:
	TestVerticalSway(const Float2& startPosition) : TestObject(startPosition) {}

protected:
	void OnTestInit() override;
};