#pragma once

#include "Asylum_Demon.h"

NS_BEGIN(Client)

constexpr f32_t    fBoss_AttackRange        = 4.f;
constexpr f32_t    fBoss_RunThreshold       = 10.f;
constexpr f32_t    fBoss_WalkThreshold      = 5.f;
constexpr f32_t    fBoss_SteerSpeed         = 120.f;
constexpr f32_t    fBoss_AttackCooldownTime = 1.2f;

constexpr uint32_t g_BossAttacks[] = {
	ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_DOWN_RIGHT),
	ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_DOWN_LEFT),
	ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWEEP_LEFT_TO_RIGHT),
	ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWEEP_RIGHT_TO_LEFT),
	ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SLAM_DOWN),
};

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
};

class CState_Attack final : public IBossState
{
public:
	explicit CState_Attack(uint32_t iAnimIndex) : m_iAnimIndex{ iAnimIndex } {}
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
private:
	uint32_t m_iAnimIndex = {};
};

class CState_Appear final : public IBossState
{
public:
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
};

NS_END
