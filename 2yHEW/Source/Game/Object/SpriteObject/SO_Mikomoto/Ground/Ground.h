#pragma once
#include "../../SpriteObjectBase.h"

class CShowObject;

class Ground :
    public SpriteObjectBase
{
public:
    Ground();
    ~Ground() override = default;

private:
    void OnInit() override;
    void OnUpdate() override;
    void OnDraw() override;

private:
    CShowObject* m_pShowComponent = nullptr;
};