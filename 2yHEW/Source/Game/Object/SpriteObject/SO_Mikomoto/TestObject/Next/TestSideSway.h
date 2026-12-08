#pragma once
#include "../TestObject.h"
class TestSideSway : public TestObject
{
public:
	TestSideSway(const Float2& startPosition) : TestObject(startPosition) {}

protected:
	void OnTestInit() override;
};