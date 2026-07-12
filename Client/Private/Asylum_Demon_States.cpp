#include "Asylum_Demon_States.h"
#include "GameInstance.h"

NS_BEGIN(Client)

using STATE_ENUM = CAsylum_Demon::ASYLUM_DEMON_STATE;

namespace
{
#ifdef _DEBUG
	int32_t g_iDebugForceAttack = -1;
#endif

	constexpr f32_t    fBoss_RunThreshold       = 8.f;
	constexpr f32_t    fBoss_WalkThreshold      = 5.f;
	constexpr f32_t    fBoss_SteerSpeed         = 120.f;
	constexpr f32_t    fBoss_AttackCooldownTime = 0.f;
	constexpr f32_t    fBoss_AttackSteerSpeed   = 60.f;
	constexpr f32_t    fBoss_RepositionTimeout  = 3.f;
	constexpr f32_t    fBoss_AttackDamage       = 80.f;

	typedef struct tagBossAttackDef
	{
		uint32_t iAnimIndex;
		f32_t    fTriggerRange;
		f32_t    fMinRange;
		f32_t    fSteerStart;
		f32_t    fSteerEnd;
		f32_t    fHitStart;
		f32_t    fHitEnd;
	} BOSS_ATTACK;

	constexpr BOSS_ATTACK g_BossAttacks[] = {
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_DOWN_RIGHT),        8.5f, 7.5f,  0.f, 0.3f,  0.25f, 0.35f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_DOWN_LEFT),         8.5f, 7.5f,  0.f, 0.3f,  0.3f, 0.4f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_RIGHT_TO_LEFT),     7.5f, 6.5f, 0.f, 0.3f,   0.2f, 0.35f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_LEFT_TO_RIGHT),     7.5f, 6.5f, 0.f, 0.3f,   0.3f, 0.45f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SLAM_DOWN),               4.f,  3.f,  0.f, 0.3f,   0.3f, 0.4f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::JUMP_SWING_DOWN_ONE_HAND),12.f, 11.f,  0.f, 0.35f, 0.3f, 0.45f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::BUTT_DROP),               2.5f, 2.f,  0.f, 0.2f,   0.f, 0.f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::CHARGE_SWING_DOWN),       8.5f, 7.5f,  0.f, 0.4f,  0.35f, 0.5f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_LEFT_TO_RIGHT_2),   6.5f, 5.5f, 0.f, 0.35f,  0.2f, 0.35f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::SWING_DOWN_RIGHT_2),      8.f,  7.f, 0.f, 0.3f,    0.30f, 0.45f },
		{ ETOUI(CAsylum_Demon::ASYLUM_DEMON_STATE::JUMP_SWING_DOWN_TWO_HAND),10.f, 9.f,  0.f, 0.3f,   0.25f, 0.4f },
	};
}

// ─── Idle ────────────────────────────────────────────────────────────────────

void CState_Idle::Enter(CAsylum_Demon& boss)
{
	boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::IDLE), true);
}

void CState_Idle::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	boss.m_pModelCom->Play_Animation(fTimeDelta);
	boss.Update_Ground(fTimeDelta);

	if (!boss.m_isMeeting || !boss.m_pTargetTransformCom)
		return;

	const f32_t fAngle = boss.m_pTransformCom->Compute_SignedAngleToTarget(boss.m_pTargetTransformCom);
	const f32_t fDist = boss.m_pTransformCom->Compute_DistanceToTarget(boss.m_pTargetTransformCom);

	if (fabsf(fAngle) >= 135.f)
	{
		uint32_t iAnim = ETOUI(fAngle > 0.f ? STATE_ENUM::TURN_RIGHT_180 : STATE_ENUM::TURN_LEFT_180);
		boss.Change_State(make_unique<CState_Turn>(iAnim, fAngle));
		return;
	}
	if (fabsf(fAngle) >= 90.f)
	{
		uint32_t iAnim = ETOUI(fAngle > 0.f ? STATE_ENUM::TURN_RIGHT_90 : STATE_ENUM::TURN_LEFT_90);
		boss.Change_State(make_unique<CState_Turn>(iAnim, fAngle));
		return;
	}

#ifdef _DEBUG
	if (g_iDebugForceAttack >= 0)
	{
		f32_t fForcedRange = 0.f;
		for (const auto& atk : g_BossAttacks)
			if (atk.iAnimIndex == static_cast<uint32_t>(g_iDebugForceAttack))
				{ fForcedRange = atk.fTriggerRange; break; }

		if (boss.m_fAttackCooldown <= 0.f && fDist <= fForcedRange)
		{
			boss.Change_State(make_unique<CState_Attack>(static_cast<uint32_t>(g_iDebugForceAttack)));
			return;
		}
		if (fDist > fForcedRange)
		{
			boss.Change_State(make_unique<CState_Move>());
			return;
		}
		return;
	}
#endif

	int32_t immediateIdx[_countof(g_BossAttacks)];
	int32_t immediateCount = 0;
	int32_t repositionIdx[_countof(g_BossAttacks)];
	int32_t repositionCount = 0;

	for (int32_t i = 0; i < static_cast<int32_t>(_countof(g_BossAttacks)); ++i)
	{
		const BOSS_ATTACK& atk = g_BossAttacks[i];
		if (fDist > atk.fTriggerRange) continue;
		if (fDist >= atk.fMinRange)
			immediateIdx[immediateCount++] = i;
		else
			repositionIdx[repositionCount++] = i;
	}

	if (boss.m_fAttackCooldown <= 0.f)
	{
		if (immediateCount > 0)
		{
			const BOSS_ATTACK& atk = g_BossAttacks[immediateIdx[rand() % immediateCount]];
			boss.Change_State(make_unique<CState_Attack>(atk.iAnimIndex));
			return;
		}
		if (repositionCount > 0)
		{
			const BOSS_ATTACK& atk = g_BossAttacks[repositionIdx[rand() % repositionCount]];
			boss.Change_State(make_unique<CState_Reposition>(atk.iAnimIndex, atk.fMinRange));
			return;
		}
	}
	if (immediateCount == 0 && repositionCount == 0)
	{
		boss.Change_State(make_unique<CState_Move>());
		return;
	}
}

// ─── Turn ────────────────────────────────────────────────────────────────────

void CState_Turn::Enter(CAsylum_Demon& boss)
{
	XMStoreFloat4(&m_vStartLook,  boss.m_pTransformCom->Get_State(STATE::LOOK));
	XMStoreFloat4(&m_vStartRight, boss.m_pTransformCom->Get_State(STATE::RIGHT));
	boss.m_pModelCom->Set_Animation(m_iAnimIndex, false);
}

void CState_Turn::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	const f32_t    fTotalAngle = m_fTotalAngle;
	const float4_t vStartLook  = m_vStartLook;
	const float4_t vStartRight = m_vStartRight;

	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	boss.m_pModelCom->Clear_RootBoneRotation();
	f32_t    fProgress = boss.m_pModelCom->Get_CurrentAnimProgress();
	matrix_t matRot    = XMMatrixRotationY(XMConvertToRadians(fTotalAngle * fProgress));
	boss.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&vStartLook),  matRot)));
	boss.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&vStartRight), matRot)));

	if (bFinished)
	{
		matrix_t matFinal = XMMatrixRotationY(XMConvertToRadians(fTotalAngle));
		boss.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&vStartLook),  matFinal)));
		boss.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&vStartRight), matFinal)));
		boss.m_pModelCom->Clear_RootBoneRotation();
		boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::IDLE), true);
		//boss.m_pModelCom->Skip_Blend();
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}
}

// ─── Move ────────────────────────────────────────────────────────────────────

void CState_Move::Enter(CAsylum_Demon& boss)
{
	m_bRunning = boss.m_pTransformCom->Compute_DistanceToTarget(boss.m_pTargetTransformCom) > fBoss_RunThreshold;
	boss.m_pModelCom->Set_Animation(
		m_bRunning ? ETOUI(STATE_ENUM::RUN_FORWARD) : ETOUI(STATE_ENUM::WALK_FORWARD), true);
}

void CState_Move::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(boss.m_pTransformCom->Get_WorldMatrixPtr()));
	boss.Move_WithCollision(vWorldDelta);
	boss.Update_Ground(fTimeDelta);

	if (!boss.m_pTargetTransformCom)
	{
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}

	const f32_t fDist  = boss.m_pTransformCom->Compute_DistanceToTarget(boss.m_pTargetTransformCom);
	const f32_t fAngle = boss.m_pTransformCom->Compute_SignedAngleToTarget(boss.m_pTargetTransformCom);

	bool_t bShouldStop = fabsf(fAngle) > 90.f;
	if (!bShouldStop)
	{
#ifdef _DEBUG
		if (g_iDebugForceAttack >= 0)
		{
			for (const auto& atk : g_BossAttacks)
				if (atk.iAnimIndex == static_cast<uint32_t>(g_iDebugForceAttack))
					{ bShouldStop = (fDist <= atk.fTriggerRange); break; }
		}
		else
#endif
		{
			for (const auto& atk : g_BossAttacks)
				if (fDist <= atk.fTriggerRange) { bShouldStop = true; break; }
		}
	}

	if (bShouldStop)
	{
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}

	f32_t fSteer = max(-fBoss_SteerSpeed * fTimeDelta, min(fBoss_SteerSpeed * fTimeDelta, fAngle));
	matrix_t matSteer = XMMatrixRotationY(XMConvertToRadians(fSteer));
	boss.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(boss.m_pTransformCom->Get_State(STATE::LOOK),  matSteer)));
	boss.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(boss.m_pTransformCom->Get_State(STATE::RIGHT), matSteer)));

	if (m_bRunning && fDist <= fBoss_WalkThreshold)
	{
		m_bRunning = false;
		boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::WALK_FORWARD), true);
	}
	else if (!m_bRunning && fDist > fBoss_RunThreshold)
	{
		m_bRunning = true;
		boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::RUN_FORWARD), true);
	}
}

// ─── Reposition ──────────────────────────────────────────────────────────────

void CState_Reposition::Enter(CAsylum_Demon& boss)
{
	m_fTimer = fBoss_RepositionTimeout;

	constexpr uint32_t moveAnims[] = {
		ETOUI(STATE_ENUM::WALK_BACKWARD),
		ETOUI(STATE_ENUM::WALK_LEFT),
		ETOUI(STATE_ENUM::WALK_RIGHT),
		ETOUI(STATE_ENUM::JUMP_LAND)
	};
	m_iMoveAnim = moveAnims[rand() % _countof(moveAnims)];
	boss.m_pModelCom->Set_Animation(m_iMoveAnim, true);
}

void CState_Reposition::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(boss.m_pTransformCom->Get_WorldMatrixPtr()));
	boss.Move_WithCollision(vWorldDelta);

	if (m_iMoveAnim == ETOUI(STATE_ENUM::JUMP_LAND))
	{
		boss.Update_Ground(fTimeDelta);

		if (bFinished)
		{
			const f32_t fDist = boss.m_pTransformCom->Compute_DistanceToTarget(boss.m_pTargetTransformCom);
			if (fDist >= m_fMinRange)
				boss.Change_State(make_unique<CState_Attack>(m_iAttackAnim));
			else
				boss.Change_State(make_unique<CState_Idle>());
		}
		return;
	}

	boss.Update_Ground(fTimeDelta);

	if (!boss.m_pTargetTransformCom)
	{
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}

	const f32_t fDist  = boss.m_pTransformCom->Compute_DistanceToTarget(boss.m_pTargetTransformCom);
	const f32_t fAngle = boss.m_pTransformCom->Compute_SignedAngleToTarget(boss.m_pTargetTransformCom);

	f32_t fSteer = max(-fBoss_SteerSpeed * fTimeDelta, min(fBoss_SteerSpeed * fTimeDelta, fAngle));
	matrix_t matSteer = XMMatrixRotationY(XMConvertToRadians(fSteer));
	boss.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(boss.m_pTransformCom->Get_State(STATE::LOOK),  matSteer)));
	boss.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(boss.m_pTransformCom->Get_State(STATE::RIGHT), matSteer)));

	if (fDist >= m_fMinRange)
	{
		boss.Change_State(make_unique<CState_Attack>(m_iAttackAnim));
		return;
	}

	m_fTimer -= fTimeDelta;
	if (m_fTimer <= 0.f)
	{
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}
}

// ─── Attack ──────────────────────────────────────────────────────────────────

void CState_Attack::Enter(CAsylum_Demon& boss)
{
	for (const auto& atk : g_BossAttacks)
	{
		if (atk.iAnimIndex == m_iAnimIndex)
		{
			m_fSteerStart = atk.fSteerStart;
			m_fSteerEnd   = atk.fSteerEnd;
			m_fHitStart   = atk.fHitStart;
			m_fHitEnd     = atk.fHitEnd;
			break;
		}
	}
	boss.m_pModelCom->Set_Animation(m_iAnimIndex, false);
}

void CState_Attack::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	const f32_t fProgress = boss.m_pModelCom->Get_CurrentAnimProgress();

	if (boss.m_pTargetTransformCom && fProgress >= m_fSteerStart && fProgress <= m_fSteerEnd)
	{
		const f32_t fAngle = boss.m_pTransformCom->Compute_SignedAngleToTarget(boss.m_pTargetTransformCom);
		f32_t fSteer = max(-fBoss_AttackSteerSpeed * fTimeDelta, min(fBoss_AttackSteerSpeed * fTimeDelta, fAngle));
		matrix_t matSteer = XMMatrixRotationY(XMConvertToRadians(fSteer));
		boss.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(boss.m_pTransformCom->Get_State(STATE::LOOK),  matSteer)));
		boss.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(boss.m_pTransformCom->Get_State(STATE::RIGHT), matSteer)));
	}

	const bool_t bInHitWindow = fProgress >= m_fHitStart && fProgress <= m_fHitEnd;
	boss.m_bAttackColliderActive = bInHitWindow;

	if (!m_bHasHit && bInHitWindow)
	{
		CGameInstance::Get().Add_HitBox(boss.m_pAttackColliderCom, &boss, fBoss_AttackDamage,
			[this](CGameObject*) { m_bHasHit = true; });
	}

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(boss.m_pTransformCom->Get_WorldMatrixPtr()));
	boss.Move_WithCollision(vWorldDelta);
	boss.Update_Ground(fTimeDelta);

	if (bFinished)
	{
		boss.m_fAttackCooldown = fBoss_AttackCooldownTime;
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}
}

// ─── LandingHit ──────────────────────────────────────────────────────────────

void CState_LandingHit::Enter(CAsylum_Demon& boss)
{
	boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::LANDING_ATTACK_HIT), false);
}

void CState_LandingHit::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(boss.m_pTransformCom->Get_WorldMatrixPtr()));
	boss.Move_WithCollision(vWorldDelta);
	boss.Update_Ground(fTimeDelta);

	if (bFinished)
	{
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}
}

// ─── LookUpIdle ──────────────────────────────────────────────────────────────

void CState_LookUp::Enter(CAsylum_Demon& boss)
{
	boss.m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), 0.f);
	boss.m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(-3.5f, -2.f, 28.5f, 1.f));

	boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::LOOK_UP), false);
}

void CState_LookUp::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta);

	if (bFinished)
		boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::LOOK_UP_IDLE), true);
}

// ─── Appear ──────────────────────────────────────────────────────────────────

void CState_Appear::Enter(CAsylum_Demon& boss)
{
	boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::APPEAR), false);

	constexpr f32_t fMaxFallProbe = 100.f;
	/* 스폰 발판 위에 서 있는 상태라 발끝 높이에서 쏘면 발판 표면에 거리 0으로 히트함 (Debug/Release 부동소수점 차이로
	   히트 여부가 갈렸음) — 발판 표면 아래에서 쏘아 착지할 아레나 바닥을 잡는다 */
	constexpr f32_t fProbeStartOffset = 0.1f;

	vector_t vPos = boss.m_pTransformCom->Get_State(STATE::POSITION);
	f32_t fStartY = XMVectorGetY(vPos);

	vector_t vProbeOrigin = vPos - XMVectorSet(0.f, fProbeStartOffset, 0.f, 0.f);

	f32_t fHitDistance = {};
	f32_t fGroundY = boss.m_pCollisionCom->Raycast(vProbeOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), fMaxFallProbe, &fHitDistance)
		? (fStartY - fProbeStartOffset) - fHitDistance
		: fStartY;

	m_fFallScale = (0.001f < fabsf(boss.m_fAppearFallY)) ? (fGroundY - fStartY) / boss.m_fAppearFallY : 1.f;
}

void CState_Appear::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	constexpr f32_t fAppearSpeedMul = 1.5f;

	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta * fAppearSpeedMul, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(boss.m_pTransformCom->Get_WorldMatrixPtr()));
	vector_t vScaledDelta = XMVectorSetY(vWorldDelta, XMVectorGetY(vWorldDelta) * m_fFallScale);

	boss.m_pTransformCom->Set_State(STATE::POSITION, boss.m_pTransformCom->Get_State(STATE::POSITION) + vScaledDelta);

	if (bFinished)
	{
		boss.Update_Ground(fTimeDelta * fAppearSpeedMul);
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}
}

NS_END
