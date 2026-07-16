#include "Hit_Manager.h"
#include "Collider.h"

CHit_Manager::CHit_Manager()
{
}

CHit_Manager::~CHit_Manager()
{
}

void CHit_Manager::Add_HitBox(shared_ptr<CCollider> pCollider, CGameObject* pOwner, int32_t iTeam, f32_t fDamage, function<void(CGameObject*)> OnLanded)
{
	if (!pCollider)
		return;

	m_HitBoxes.push_back({ pCollider, pOwner, iTeam, fDamage, OnLanded });
}

void CHit_Manager::Add_HurtBox(shared_ptr<CCollider> pCollider, CGameObject* pOwner, int32_t iTeam, function<void(f32_t, CGameObject*, float3_t)> OnHit)
{
	if (!pCollider)
		return;

	m_HurtBoxes.push_back({ pCollider, pOwner, iTeam, OnHit });
}

void CHit_Manager::Check_Hits()
{
	for (const auto& HitBox : m_HitBoxes)
	{
		for (const auto& HurtBox : m_HurtBoxes)
		{
			if (HitBox.iTeam == HurtBox.iTeam)
				continue;

			if (!HitBox.pCollider->Intersect(HurtBox.pCollider))
				continue;

			if (HurtBox.OnHit)
				HurtBox.OnHit(HitBox.fDamage, HitBox.pOwner, HitBox.pCollider->Get_Position());

			if (HitBox.OnLanded)
				HitBox.OnLanded(HurtBox.pOwner);

			break;
		}
	}
}

void CHit_Manager::Clear()
{
	m_HitBoxes.clear();
	m_HurtBoxes.clear();
}

unique_ptr<CHit_Manager> CHit_Manager::Create()
{
	return unique_ptr<CHit_Manager>(new CHit_Manager());
}
