#include "Asylum_Demon_States.h"
#include "GameInstance.h"

#include "Effect_Particle.h"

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

	constexpr f32_t    fBoss_LandShakeIntensity   = 0.45f;
	constexpr f32_t    fBoss_LandShakeDuration    = 0.8f;
	constexpr f32_t    fBoss_WeaponShakeIntensity = 0.3f;
	constexpr f32_t    fBoss_WeaponShakeDuration  = 0.6f;

	/* BUTT_DROP(a00_3008)은 루트본 Y가 전 구간 0이라 위치로 착지 감지 불가 —
	   bin FK 검증 결과 Pelvis 월드 Y가 정점(prog 0.50) 후 prog 0.56에 바닥 도달 */
	constexpr f32_t    fBoss_ButtDropImpactProgress = 0.56f;

	/* 걷기(a00_0200)/달리기(a00_0500) 발접지 progress — c2232.bin 발 본 FK 최저점 검증값 */
	constexpr f32_t    fBoss_WalkFootA = 0.055f;
	constexpr f32_t    fBoss_WalkFootB = 0.225f;
	constexpr f32_t    fBoss_RunFootA  = 0.375f;
	constexpr f32_t    fBoss_RunFootB  = 0.91f;

	/* 이전→현재 진행도 사이에 fMark를 지났는지 (루프 랩어라운드 포함) */
	bool_t Crossed(f32_t fPrev, f32_t fCur, f32_t fMark)
	{
		if (fPrev < 0.f)
			return false;
		if (fPrev <= fCur)
			return fPrev < fMark && fMark <= fCur;
		return fMark > fPrev || fMark <= fCur;
	}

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

void CState_Death::Enter(CAsylum_Demon& boss)
{
	boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::DEATH), false);

	/* 사망 포효 */
	CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_v_sibou"), 1.f);

	/* 보스 사망 → 보스 BGM 정지하고 바람 BGM으로 복귀 */
	CGameInstance::Get().Stop_Sound(TEXT("BGM_m180100001"));
	CGameInstance::Get().Play_BGM(TEXT("BGM_Wind"), 0.3f);

	float3_t vPos;
	XMStoreFloat3(&vPos, boss.m_pTransformCom->Get_State(STATE::POSITION));
	boss.m_pDeathAshes = Spawn_BossDeathAshes(vPos);
}

void CState_Death::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	if (!m_bAnimFinished)
	{
		/* 쓰러지는 사망 애니가 끝나면 디졸브 단계로 진입 (재는 Enter에서 이미 방출 중) */
		if (boss.m_pModelCom->Play_Animation(fTimeDelta))
		{
			m_bAnimFinished = true;
			boss.m_isDissolving = true;

			CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_taoreru"), 1.f);
		}

		boss.Update_Ground(fTimeDelta);
		return;
	}

	/* 재가 피어오르는 동안 몸이 서서히 소멸 → 완전히 사라지면 오브젝트 제거(오너 소멸로 재 이펙트도 정리됨) */
	constexpr f32_t fDissolveDuration = 2.5f;
	m_fDissolveTimer += fTimeDelta;
	boss.m_fDissolveAmount = min(1.f, m_fDissolveTimer / fDissolveDuration);

	if (boss.m_fDissolveAmount >= 1.f)
	{
		/* 완전히 소멸했으니 재 방출을 멈춘다(남은 재는 수명대로 사라짐) */
		if (boss.m_pDeathAshes)
			boss.m_pDeathAshes->Stop_Emit();

		boss.Set_Dead();
	}
}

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
	m_fPrevProgress = -1.f;
}

void CState_Move::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	/* 발접지 순간에 발소리 (걷기/달리기별 검증된 progress 통과 시 1회) */
	f32_t fProgress = boss.m_pModelCom->Get_CurrentAnimProgress();
	f32_t fFootA = m_bRunning ? fBoss_RunFootA : fBoss_WalkFootA;
	f32_t fFootB = m_bRunning ? fBoss_RunFootB : fBoss_WalkFootB;
	if (Crossed(m_fPrevProgress, fProgress, fFootA) || Crossed(m_fPrevProgress, fProgress, fFootB))
		CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_foot"), 1.f);
	m_fPrevProgress = fProgress;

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
		m_fPrevProgress = -1.f;
	}
	else if (!m_bRunning && fDist > fBoss_RunThreshold)
	{
		m_bRunning = true;
		boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::RUN_FORWARD), true);
		m_fPrevProgress = -1.f;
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

	if (m_iMoveAnim == ETOUI(STATE_ENUM::JUMP_LAND))
		CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_foot_slice"));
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

	/* 스윙 휘두르는 소리는 타격 직전에 나오도록 히트 시작보다 살짝 앞선 지점에 예약 */
	m_fSwingPoint = max(0.f, m_fHitStart - 0.12f);

	/* 공격 시작 시 데몬 기합 (v_kougeki1/2 랜덤) */
	CGameInstance::Get().Play_Sound((rand() & 1) ? TEXT("Chr_c2232_v_kougeki1") : TEXT("Chr_c2232_v_kougeki2"), 1.f);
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

	/* 무기 스윙 휘두르는 바람소리 (타격 직전 1회) */
	if (!m_bSwingPlayed && fProgress >= m_fSwingPoint)
	{
		m_bSwingPlayed = true;
		CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_weapon_swing"), 1.f);
	}

	const bool_t bInHitWindow = fProgress >= m_fHitStart && fProgress <= m_fHitEnd;
	boss.m_bAttackColliderActive = bInHitWindow;

	if (!m_bHasHit && bInHitWindow)
	{
		CGameInstance::Get().Add_HitBox(boss.m_pAttackColliderCom, &boss, ETOI(TEAM::ENEMY), fBoss_AttackDamage,
			[this](CGameObject*) { m_bHasHit = true; });
	}

	if (!m_bGroundShaken)
	{
		if (m_iAnimIndex == ETOUI(STATE_ENUM::BUTT_DROP))
		{
			/* 엉덩방아: 착지 시점에 1회 카메라 쉐이크 */
			if (fProgress >= fBoss_ButtDropImpactProgress)
			{
				m_bGroundShaken = true;
				boss.Shake_Camera(fBoss_LandShakeIntensity, fBoss_LandShakeDuration);

				CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_dokan"), 1.f);
				CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_land"), 1.f);

				float3_t vImpact;
				XMStoreFloat3(&vImpact, boss.m_pTransformCom->Get_State(STATE::POSITION));
				Spawn_ImpactEffect(vImpact);
			}
		}
		else if (fProgress >= m_fHitStart)
		{
			/* 히트 윈도우 진입 후 무기 콜라이더가 지면에 닿는 순간 1회 카메라 쉐이크 */
			constexpr f32_t fWeaponProbeUp    = 1.f;
			constexpr f32_t fWeaponTouchRange = 0.7f;

			float3_t vWeaponPos = boss.m_pAttackColliderCom->Get_Position();
			f32_t fHitDistance = {};
			if (boss.m_pCollisionCom->Raycast(XMLoadFloat3(&vWeaponPos) + XMVectorSet(0.f, fWeaponProbeUp, 0.f, 0.f),
				XMVectorSet(0.f, -1.f, 0.f, 0.f), fWeaponProbeUp + fWeaponTouchRange, &fHitDistance))
			{
				m_bGroundShaken = true;
				boss.Shake_Camera(fBoss_WeaponShakeIntensity, fBoss_WeaponShakeDuration);

				CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_weapon_zimen"), 1.f);
				CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_dokan"), 1.f);

				float3_t vImpact = float3_t(vWeaponPos.x, (vWeaponPos.y + fWeaponProbeUp) - fHitDistance, vWeaponPos.z);
				Spawn_ImpactEffect(vImpact);
			}
		}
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

	CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_v_unari3"), 1.f);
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

	/* 등장 위협 포효 */
	CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_v_ikaku"), 1.f);

	constexpr f32_t fMaxFallProbe = 100.f;
	constexpr f32_t fProbeStartOffset = 0.1f;

	vector_t vPos = boss.m_pTransformCom->Get_State(STATE::POSITION);
	f32_t fStartY = XMVectorGetY(vPos);

	vector_t vProbeOrigin = vPos - XMVectorSet(0.f, fProbeStartOffset, 0.f, 0.f);

	f32_t fHitDistance = {};
	f32_t fGroundY = boss.m_pCollisionCom->Raycast(vProbeOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), fMaxFallProbe, &fHitDistance)
		? (fStartY - fProbeStartOffset) - fHitDistance
		: fStartY;

	m_fFallScale = (0.001f < fabsf(boss.m_fAppearFallY)) ? (fGroundY - fStartY) / boss.m_fAppearFallY : 1.f;
	m_fGroundY   = fGroundY;
}

void CState_Appear::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	constexpr f32_t fAppearSpeedMul = 1.5f;

	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta * fAppearSpeedMul, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(boss.m_pTransformCom->Get_WorldMatrixPtr()));
	vector_t vScaledDelta = XMVectorSetY(vWorldDelta, XMVectorGetY(vWorldDelta) * m_fFallScale);

	boss.m_pTransformCom->Set_State(STATE::POSITION, boss.m_pTransformCom->Get_State(STATE::POSITION) + vScaledDelta);

	/* 하강 중 발이 지면에 닿는 순간 1회 카메라 쉐이크 */
	if (!m_bLanded && XMVectorGetY(vScaledDelta) < 0.f &&
		XMVectorGetY(boss.m_pTransformCom->Get_State(STATE::POSITION)) <= m_fGroundY + 0.05f)
	{
		m_bLanded = true;
		boss.Shake_Camera(fBoss_LandShakeIntensity, fBoss_LandShakeDuration);

		CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_dokan"), 1.f);
		CGameInstance::Get().Play_Sound(TEXT("Chr_c2232_land"), 1.f);

		float3_t vImpact;
		XMStoreFloat3(&vImpact, XMVectorSetY(boss.m_pTransformCom->Get_State(STATE::POSITION), m_fGroundY));
		Spawn_ImpactEffect(vImpact);
	}

	if (bFinished)
	{
		boss.Update_Ground(fTimeDelta * fAppearSpeedMul);
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}
}

NS_END
