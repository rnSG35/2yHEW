//#include "../../../Framework/Pch.h"
#include "CBoxCollider.h"

#include "../Transform/CTransform.h"
#include "../..//Object/GameObject.h"
//#include "../../"
CBoxCollider::~CBoxCollider()
{

}

void CBoxCollider::Initialize()
{

}

bool CBoxCollider::CheckOverlap(const CBoxCollider & other, Float2 & overlap) const
{
	return false;
}

Float2 CBoxCollider::GetCollitionCenter() const
{
	return Float2();
}
