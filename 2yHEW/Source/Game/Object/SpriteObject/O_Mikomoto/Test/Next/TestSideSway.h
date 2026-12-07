#pragma once
#include "../Test.h"
class TestSideSway :
    public Test
{
public:
    TestSideSway(const Float2& startPosition) : Test(startPosition) {}

protected:
    void OnTestInit() override;
};