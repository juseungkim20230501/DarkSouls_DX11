#include "Collision_Manager.h"
#include "Transform.h"

CCollision_Manager::CCollision_Manager()
{
}

CCollision_Manager::~CCollision_Manager()
{
}

void CCollision_Manager::Add_Collider(shared_ptr<CTransform> pTransformCom, f32_t fRadius, f32_t fHalfHeight)
{
	if (!pTransformCom)
		return;

	m_Colliders.push_back({ pTransformCom, fRadius, fHalfHeight });
}

bool_t CCollision_Manager::Check_Collision(const shared_ptr<CTransform>& pSelfTransformCom, fvector_t vProposedPos, f32_t fSelfRadius, f32_t fSelfHalfHeight)
{
	for (const auto& Entry : m_Colliders)
	{
		if (Entry.pTransformCom == pSelfTransformCom)
			continue;

		vector_t vOtherPos = Entry.pTransformCom->Get_State(STATE::POSITION);
		vector_t vDelta2D  = XMVectorSetY(vProposedPos - vOtherPos, 0.f);
		f32_t    fDist     = XMVectorGetX(XMVector3Length(vDelta2D));

		if (fDist >= fSelfRadius + Entry.fRadius)
			continue;

		f32_t fHeightDist = fabsf(XMVectorGetY(vProposedPos) - XMVectorGetY(vOtherPos));

		if (fHeightDist >= fSelfHalfHeight + Entry.fHalfHeight)
			continue;

		return true;
	}

	return false;
}

void CCollision_Manager::Clear()
{
	m_Colliders.clear();
}

unique_ptr<CCollision_Manager> CCollision_Manager::Create()
{
	return unique_ptr<CCollision_Manager>(new CCollision_Manager());
}
