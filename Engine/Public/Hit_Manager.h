#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CCollider;
class CGameObject;

class CHit_Manager final
{
private:
	CHit_Manager();

public:
	~CHit_Manager();

public:
	void   Add_HitBox(shared_ptr<CCollider> pCollider, CGameObject* pOwner, int32_t iTeam, f32_t fDamage, function<void(CGameObject* pTarget)> OnLanded = nullptr);
	void   Add_HurtBox(shared_ptr<CCollider> pCollider, CGameObject* pOwner, int32_t iTeam, function<void(f32_t fDamage, CGameObject* pAttacker, float3_t vHitPos)> OnHit);
	void   Check_Hits();

	void   Clear();

private:
	typedef struct tagHitBox
	{
		shared_ptr<CCollider> pCollider;
		CGameObject*           pOwner   = { nullptr };
		int32_t                iTeam    = {};
		f32_t                  fDamage  = {};
		function<void(CGameObject*)> OnLanded = { nullptr };
	} HITBOX;

	typedef struct tagHurtBox
	{
		shared_ptr<CCollider>              pCollider;
		CGameObject*                       pOwner = { nullptr };
		int32_t                            iTeam  = {};
		function<void(f32_t, CGameObject*, float3_t)> OnHit = { nullptr };
	} HURTBOX;

	vector<HITBOX>  m_HitBoxes;
	vector<HURTBOX> m_HurtBoxes;

public:
	static unique_ptr<CHit_Manager> Create();
};

NS_END
