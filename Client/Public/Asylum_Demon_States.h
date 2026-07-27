#pragma once

#include "Asylum_Demon.h"

NS_BEGIN(Client)

class IBossState
{
public:
	virtual ~IBossState() = default;
	virtual void Enter(CAsylum_Demon& boss)                    PURE;
	virtual void Update(CAsylum_Demon& boss, f32_t fTimeDelta) PURE;
	virtual void Exit(CAsylum_Demon& boss)                     PURE;
};

class CState_Idle final : public IBossState
{
public:
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
};

class CState_Death final : public IBossState
{
public:
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}

private:
	bool_t m_bAnimFinished  = { false };
	f32_t  m_fDissolveTimer = { 0.f };
};

class CState_Turn final : public IBossState
{
public:
	CState_Turn(uint32_t iAnimIndex, float fTotalAngle)
		: m_iAnimIndex{ iAnimIndex }, m_fTotalAngle{ fTotalAngle } {}
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
private:
	uint32_t m_iAnimIndex  = {};
	f32_t    m_fTotalAngle = {};
	float4_t m_vStartLook  = {};
	float4_t m_vStartRight = {};
};

class CState_Move final : public IBossState
{
public:
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
private:
	bool_t m_bRunning = false;
	f32_t  m_fPrevProgress = { -1.f };
};

class CState_Reposition final : public IBossState
{
public:
	CState_Reposition(uint32_t iAttackAnim, f32_t fMinRange)
		: m_iAttackAnim{ iAttackAnim }, m_fMinRange{ fMinRange } {}
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
private:
	uint32_t m_iAttackAnim = {};
	f32_t    m_fMinRange   = {};
	f32_t    m_fTimer      = {};
	uint32_t m_iMoveAnim   = {};
};

class CState_Attack final : public IBossState
{
public:
	explicit CState_Attack(uint32_t iAnimIndex) : m_iAnimIndex{ iAnimIndex } {}
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
private:
	uint32_t m_iAnimIndex  = {};
	f32_t    m_fSteerStart = 0.f;
	f32_t    m_fSteerEnd   = 1.f;
	f32_t    m_fHitStart   = 0.f;
	f32_t    m_fHitEnd     = 0.f;
	bool_t   m_bHasHit     = { false };
	bool_t   m_bGroundShaken = { false };
	bool_t   m_bSwingPlayed  = { false };
	f32_t    m_fSwingPoint   = { 0.f };
};

class CState_LandingHit final : public IBossState
{
public:
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
};

class CState_LookUp final : public IBossState
{
public:
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
};

class CState_Appear final : public IBossState
{
public:
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
private:
	f32_t  m_fFallScale = { 1.f };
	f32_t  m_fGroundY   = {};
	bool_t m_bLanded    = { false };
};

NS_END
