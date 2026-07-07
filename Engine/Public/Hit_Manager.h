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
	/* 공격 콜라이더가 활성 프레임일 때만 호출 — pOwner는 공격자 식별용, OnLanded는 명중 시 맞은 대상과 함께 통지(공격당 1회 처리는 호출측에서 관리) */
	void   Add_HitBox(shared_ptr<CCollider> pCollider, CGameObject* pOwner, f32_t fDamage, function<void(CGameObject* pTarget)> OnLanded = nullptr);

	/* 피격 판정을 받을 오브젝트가 매 프레임 호출 — 명중 시 OnHit(데미지, 공격자, 히트박스 월드 위치)로 통지 */
	void   Add_HurtBox(shared_ptr<CCollider> pCollider, CGameObject* pOwner, function<void(f32_t fDamage, CGameObject* pAttacker, float3_t vHitPos)> OnHit);

	/* Object_Manager::Update 이후, Late_Update 이전에 호출 — 이번 프레임에 등록된 HitBox/HurtBox를 모두 검사 */
	void   Check_Hits();

	void   Clear();

private:
	typedef struct tagHitBox
	{
		shared_ptr<CCollider> pCollider;
		CGameObject*           pOwner   = { nullptr };
		f32_t                  fDamage  = {};
		function<void(CGameObject*)> OnLanded = { nullptr };
	} HITBOX;

	typedef struct tagHurtBox
	{
		shared_ptr<CCollider>              pCollider;
		CGameObject*                       pOwner = { nullptr };
		function<void(f32_t, CGameObject*, float3_t)> OnHit = { nullptr };
	} HURTBOX;

	vector<HITBOX>  m_HitBoxes;
	vector<HURTBOX> m_HurtBoxes;

public:
	static unique_ptr<CHit_Manager> Create();
};

NS_END
