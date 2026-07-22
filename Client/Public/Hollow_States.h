#pragma once

#include "Hollow.h"

NS_BEGIN(Client)

class IHollowState
{
public:
	virtual ~IHollowState() = default;
	virtual void Enter(CHollow& hollow)                    PURE;
	virtual void Update(CHollow& hollow, f32_t fTimeDelta) PURE;
	virtual void Exit(CHollow& hollow)                     PURE;
	virtual bool_t Can_Be_Parried(CHollow&) const { return false; }
};

class CHollowState_Idle final : public IHollowState
{
public:
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
};

class CHollowState_Turn final : public IHollowState
{
public:
	CHollowState_Turn(uint32_t iAnimIndex, f32_t fTotalAngle)
		: m_iAnimIndex{ iAnimIndex }, m_fTotalAngle{ fTotalAngle } {}
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
private:
	uint32_t m_iAnimIndex  = {};
	f32_t    m_fTotalAngle = {};
	float4_t m_vStartLook  = {};
	float4_t m_vStartRight = {};
};

class CHollowState_Move final : public IHollowState
{
public:
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
private:
	bool_t m_bRunning = { false };
};

class CHollowState_Attack final : public IHollowState
{
public:
	explicit CHollowState_Attack(uint32_t iAnimIndex) : m_iAnimIndex{ iAnimIndex } {}
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
	bool_t Can_Be_Parried(CHollow& hollow) const override;
private:
	uint32_t m_iAnimIndex  = {};
	f32_t    m_fSteerStart = 0.f;
	f32_t    m_fSteerEnd   = 1.f;
	f32_t    m_fHitStart   = 0.f;
	f32_t    m_fHitEnd     = 0.f;
	bool_t   m_bHasHit     = { false };
};

class CHollowState_Hit final : public IHollowState
{
public:
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
};

class CHollowState_Death final : public IHollowState
{
public:
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
};

class CHollowState_Moan final : public IHollowState
{
public:
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
};

class CHollowState_BackstabHit final : public IHollowState
{
public:
	explicit CHollowState_BackstabHit(uint32_t iAnimIndex = ETOUI(CHollow::HOLLOW_STATE::BACKSTAB_HIT), f32_t fSpeedMul = 0.75f)
		: m_iAnimIndex{ iAnimIndex }, m_fSpeedMul{ fSpeedMul } {}
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
private:
	uint32_t m_iAnimIndex = {};
	f32_t    m_fSpeedMul  = { 0.75f };
};

class CHollowState_Parried final : public IHollowState
{
public:
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override;
};

/* 공격이 플레이어 방패에 막혀 튕겨남 */
class CHollowState_GuardRecoil final : public IHollowState
{
public:
	void Enter(CHollow& hollow) override;
	void Update(CHollow& hollow, f32_t fTimeDelta) override;
	void Exit(CHollow& hollow) override {}
};

NS_END
