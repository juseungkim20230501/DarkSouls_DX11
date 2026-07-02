#pragma once

#include "Asylum_Demon.h"

NS_BEGIN(Client)

#ifdef _DEBUG
inline int32_t g_iDebugForceAttack = -1;
#endif

constexpr f32_t    fBoss_RunThreshold       = 8.f;
constexpr f32_t    fBoss_WalkThreshold      = 5.f;
constexpr f32_t    fBoss_SteerSpeed         = 120.f;
constexpr f32_t    fBoss_AttackCooldownTime = 0.f;
constexpr f32_t    fBoss_AttackSteerSpeed   = 60.f;
constexpr f32_t    fBoss_RepositionTimeout  = 3.f;

typedef struct tagBossAttackDef
{
	uint32_t iAnimIndex;
	f32_t    fTriggerRange;
	f32_t    fMinRange;
	f32_t    fSteerStart;
	f32_t    fSteerEnd;
} BOSS_ATTACK;

constexpr BOSS_ATTACK g_BossAttacks[] = {
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_DOWN_RIGHT),        8.5f, 7.5f,  0.f, 0.3f  },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_DOWN_LEFT),         8.5f, 7.5f,  0.f, 0.3f  },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_RIGHT_TO_LEFT),     7.5f, 6.5f, 0.f, 0.3f  },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_LEFT_TO_RIGHT),     7.5f, 6.5f, 0.f, 0.3f  },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SLAM_DOWN),               4.f,  3.f,  0.f, 0.3f  },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::JUMP_SWING_DOWN_ONE_HAND),12.f, 11.f,  0.f, 0.35f },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::BUTT_DROP),               2.5f, 2.f,  0.f, 0.2f  },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::CHARGE_SWING_DOWN),       8.5f, 7.5f,  0.f, 0.4f  },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_LEFT_TO_RIGHT_2),   6.5f, 5.5f, 0.f, 0.35f },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_DOWN_RIGHT_2),      8.f,  7.f, 0.f, 0.3f  },
	{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::JUMP_SWING_DOWN_TWO_HAND),10.f, 9.f,  0.f, 0.3f  },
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
};

class CState_Appear final : public IBossState
{
public:
	void Enter(CAsylum_Demon& boss) override;
	void Update(CAsylum_Demon& boss, f32_t fTimeDelta) override;
	void Exit(CAsylum_Demon& boss) override {}
private:
	f32_t m_fFallScale = { 1.f };
};

NS_END
