//TestVerticalSway.h
#pragma once
#include "../TestObject.h"
//---------------------------------------------------------
//上下に揺れるTest
//---------------------------------------------------------
class TestVerticalSway : public Test
{
public:
	TestVerticalSway(const Float2& startPosition) : Test(startPosition) {}

protected:
	void OnTestInit() override;
};