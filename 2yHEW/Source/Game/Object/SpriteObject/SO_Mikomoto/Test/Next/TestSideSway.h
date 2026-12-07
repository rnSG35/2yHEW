#pragma once
#include "../TestObject.h"
class TestSideSway :
    public Test
{
public:
    TestSideSway(const Float2& startPosition) : Test(startPosition) {}

protected:
    void OnTestInit() override;
};