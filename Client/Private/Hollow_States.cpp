#include "Hollow_States.h"
#include "GameInstance.h"
#include "Effect_Particle.h"

NS_BEGIN(Client)

using STATE_ENUM = CHollow::HOLLOW_STATE;

namespace
{
	constexpr f32_t fHollow_AggroRange        = 10.f;
	constexpr f32_t fHollow_AggroHeightBand   = 2.5f;
	constexpr f32_t fHollow_EyeHeight         = 1.5f;
	constexpr f32_t fHollow_TargetChestHeight = 1.f;
	constexpr f32_t fHollow_RunThreshold      = 5.f;
	constexpr f32_t fHollow_SteerSpeed        = 90.f;
	constexpr f32_t fHollow_AttackSteerSpeed  = 90.f;
	constexpr f32_t fHollow_AttackCooldownTime = 1.f;
	constexpr f32_t fHollow_AttackDamage      = 15.f;
	constexpr f32_t fHollow_BowAttackRange    = 15.f;
	constexpr f32_t fHollow_BowFireProgress   = 100.f / 160.f;
	constexpr f32_t fHollow_BowArrowDamage    = 15.f;

	typedef struct tagHollowAttackDef
	{
		uint32_t iAnimIndex;
		f32_t    fTriggerRange;
		f32_t    fSteerStart;
		f32_t    fSteerEnd;
		f32_t    fHitStart;
		f32_t    fHitEnd;
	} HOLLOW_ATTACK;

	constexpr HOLLOW_ATTACK g_HollowAttacks[] = {
		{ ETOUI(STATE_ENUM::ATTACK_1),         1.8f, 0.f, 0.3f,  0.3f,  0.45f },
		{ ETOUI(STATE_ENUM::ATTACK_2),         1.8f, 0.f, 0.3f,  0.3f,  0.45f },
		{ ETOUI(STATE_ENUM::ATTACK_3),         1.8f, 0.f, 0.3f,  0.3f,  0.45f },
		{ ETOUI(STATE_ENUM::LUNGE_ATTACK_MID), 3.5f, 0.f, 0.35f, 0.35f, 0.5f },
	};

	constexpr f32_t fHollow_MeleeStopRange = 1.8f;

	const HOLLOW_ATTACK* Find_Attack(uint32_t iAnimIndex)
	{
		for (const auto& atk : g_HollowAttacks)
			if (atk.iAnimIndex == iAnimIndex)
				return &atk;
		return nullptr;
	}

	/* 걷기(a00_0200)/달리기(a00_0500) 발접지 progress — c2500.bin 발 본 FK 최저점 검증값 */
	constexpr f32_t fHollow_WalkFootA = 0.145f;
	constexpr f32_t fHollow_WalkFootB = 0.885f;
	constexpr f32_t fHollow_RunFootA  = 0.415f;
	constexpr f32_t fHollow_RunFootB  = 0.67f;

	/* 3D 감쇠 거리: 어그로가 넓어 원거리 홀로우는 강하게 줄여 어수선함 방지 */
	constexpr f32_t fHollow_FootMin  = 2.f,  fHollow_FootMax  = 12.f;
	constexpr f32_t fHollow_VoiceMin = 3.f,  fHollow_VoiceMax = 22.f;

	/* 앞/뒤잡 치명 처형: HIT(피격·넘어짐)가 이 진행도에 도달하면 회복 모션 전에 DEATH로 전환 */
	constexpr f32_t fHollow_ExecDeathTransition = 0.5f;

	/* 이전→현재 진행도 사이에 fMark를 지났는지 (루프 랩어라운드 포함) */
	bool_t Crossed(f32_t fPrev, f32_t fCur, f32_t fMark)
	{
		if (fPrev < 0.f)
			return false;
		if (fPrev <= fCur)
			return fPrev < fMark && fMark <= fCur;
		return fMark > fPrev || fMark <= fCur;
	}
}

// ─── Idle ────────────────────────────────────────────────────────────────────

void CHollowState_Idle::Enter(CHollow& hollow)
{
	hollow.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::IDLE), true);
}

void CHollowState_Idle::Update(CHollow& hollow, f32_t fTimeDelta)
{
	hollow.m_pModelCom->Play_Animation(fTimeDelta);
	hollow.Update_Ground(fTimeDelta);

	if (!hollow.m_pTargetTransformCom)
		return;

	const f32_t fDist = hollow.m_pTransformCom->Compute_DistanceToTarget(hollow.m_pTargetTransformCom);

	if (!hollow.m_isAggro)
	{
		if (fDist > fHollow_AggroRange)
			return;

		vector_t vPos       = hollow.m_pTransformCom->Get_State(STATE::POSITION);
		vector_t vTargetPos = hollow.m_pTargetTransformCom->Get_State(STATE::POSITION);

		if (fabsf(XMVectorGetY(vTargetPos - vPos)) > fHollow_AggroHeightBand)
			return;

		if (hollow.m_pCollisionCom)
		{
			vector_t vEye          = vPos + XMVectorSet(0.f, fHollow_EyeHeight, 0.f, 0.f);
			vector_t vTargetChest  = vTargetPos + XMVectorSet(0.f, fHollow_TargetChestHeight, 0.f, 0.f);
			vector_t vToTarget     = vTargetChest - vEye;
			f32_t    fToTargetDist = XMVectorGetX(XMVector3Length(vToTarget));

			f32_t fHitDistance = {};
			if (fToTargetDist > 0.001f &&
				hollow.m_pCollisionCom->Raycast(vEye, XMVector3Normalize(vToTarget), fToTargetDist, &fHitDistance))
				return;
		}

		hollow.m_isAggro = true;
	}

	const f32_t fAngle = hollow.m_pTransformCom->Compute_SignedAngleToTarget(hollow.m_pTargetTransformCom);

	if (fabsf(fAngle) >= 135.f)
	{
		uint32_t iAnim = ETOUI(fAngle > 0.f ? STATE_ENUM::TURN_RIGHT_180 : STATE_ENUM::TURN_LEFT_180);
		hollow.Change_State(make_unique<CHollowState_Turn>(iAnim, fAngle));
		return;
	}
	if (fabsf(fAngle) >= 90.f)
	{
		uint32_t iAnim = ETOUI(fAngle > 0.f ? STATE_ENUM::TURN_RIGHT_90 : STATE_ENUM::TURN_LEFT_90);
		hollow.Change_State(make_unique<CHollowState_Turn>(iAnim, fAngle));
		return;
	}

	if (hollow.m_eVariant == CHollow::VARIANT::BOW)
	{
		if (hollow.m_fAttackCooldown <= 0.f && fDist <= fHollow_BowAttackRange)
			hollow.Change_State(make_unique<CHollowState_Attack>(ETOUI(STATE_ENUM::BOW_SHOOT_1)));
		return;
	}

	if (hollow.m_fAttackCooldown <= 0.f)
	{
		int32_t candidateIdx[_countof(g_HollowAttacks)];
		int32_t candidateCount = 0;

		for (int32_t i = 0; i < static_cast<int32_t>(_countof(g_HollowAttacks)); ++i)
		{
			if (fDist <= g_HollowAttacks[i].fTriggerRange)
				candidateIdx[candidateCount++] = i;
		}

		if (candidateCount > 0)
		{
			const HOLLOW_ATTACK& atk = g_HollowAttacks[candidateIdx[rand() % candidateCount]];
			hollow.Change_State(make_unique<CHollowState_Attack>(atk.iAnimIndex));
			return;
		}
	}

	if (fDist > fHollow_MeleeStopRange)
	{
		hollow.Change_State(make_unique<CHollowState_Move>());
		return;
	}
}

// ─── Turn ────────────────────────────────────────────────────────────────────

void CHollowState_Turn::Enter(CHollow& hollow)
{
	XMStoreFloat4(&m_vStartLook,  hollow.m_pTransformCom->Get_State(STATE::LOOK));
	XMStoreFloat4(&m_vStartRight, hollow.m_pTransformCom->Get_State(STATE::RIGHT));
	hollow.m_pModelCom->Set_Animation(m_iAnimIndex, false);
}

void CHollowState_Turn::Update(CHollow& hollow, f32_t fTimeDelta)
{
	const f32_t    fTotalAngle = m_fTotalAngle;
	const float4_t vStartLook  = m_vStartLook;
	const float4_t vStartRight = m_vStartRight;

	vector_t vRootMotionDelta{};
	bool_t bFinished = hollow.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	hollow.m_pModelCom->Clear_RootBoneRotation();
	f32_t    fProgress = hollow.m_pModelCom->Get_CurrentAnimProgress();
	matrix_t matRot    = XMMatrixRotationY(XMConvertToRadians(fTotalAngle * fProgress));
	hollow.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&vStartLook),  matRot)));
	hollow.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&vStartRight), matRot)));

	if (bFinished)
	{
		matrix_t matFinal = XMMatrixRotationY(XMConvertToRadians(fTotalAngle));
		hollow.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&vStartLook),  matFinal)));
		hollow.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(XMLoadFloat4(&vStartRight), matFinal)));
		hollow.m_pModelCom->Clear_RootBoneRotation();
		hollow.Change_State(make_unique<CHollowState_Idle>());
		return;
	}
}

// ─── Move ────────────────────────────────────────────────────────────────────

void CHollowState_Move::Enter(CHollow& hollow)
{
	m_bRunning = hollow.m_pTransformCom->Compute_DistanceToTarget(hollow.m_pTargetTransformCom) > fHollow_RunThreshold;
	hollow.m_pModelCom->Set_Animation(
		m_bRunning ? ETOUI(STATE_ENUM::RUN_FORWARD) : ETOUI(STATE_ENUM::WALK_FORWARD), true);
	m_fPrevProgress = -1.f;
}

void CHollowState_Move::Update(CHollow& hollow, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	hollow.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	/* 발접지 순간에 발소리 (3D 원샷, 홀로우 위치 기준) */
	f32_t fProgress = hollow.m_pModelCom->Get_CurrentAnimProgress();
	f32_t fFootA = m_bRunning ? fHollow_RunFootA : fHollow_WalkFootA;
	f32_t fFootB = m_bRunning ? fHollow_RunFootB : fHollow_WalkFootB;
	if (Crossed(m_fPrevProgress, fProgress, fFootA) || Crossed(m_fPrevProgress, fProgress, fFootB))
	{
		tchar_t szTag[32] = {};
		swprintf_s(szTag, TEXT("Chr_c2500_foot%d"), 1 + rand() % 4);

		float3_t vPos;
		XMStoreFloat3(&vPos, hollow.m_pTransformCom->Get_State(STATE::POSITION));
		CGameInstance::Get().Play_Sound_3D_OneShot(szTag, vPos, 0.8f, fHollow_FootMin, fHollow_FootMax);
	}
	m_fPrevProgress = fProgress;

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(hollow.m_pTransformCom->Get_WorldMatrixPtr()));
	hollow.Move_WithCollision(vWorldDelta);
	hollow.Update_Ground(fTimeDelta);

	if (!hollow.m_pTargetTransformCom)
	{
		hollow.Change_State(make_unique<CHollowState_Idle>());
		return;
	}

	const f32_t fDist  = hollow.m_pTransformCom->Compute_DistanceToTarget(hollow.m_pTargetTransformCom);
	const f32_t fAngle = hollow.m_pTransformCom->Compute_SignedAngleToTarget(hollow.m_pTargetTransformCom);

	const f32_t fStopRange = (hollow.m_eVariant == CHollow::VARIANT::BOW)
		? fHollow_BowAttackRange
		: fHollow_MeleeStopRange;

	if (fabsf(fAngle) > 90.f || fDist <= fStopRange)
	{
		hollow.Change_State(make_unique<CHollowState_Idle>());
		return;
	}

	f32_t fSteer = max(-fHollow_SteerSpeed * fTimeDelta, min(fHollow_SteerSpeed * fTimeDelta, fAngle));
	matrix_t matSteer = XMMatrixRotationY(XMConvertToRadians(fSteer));
	hollow.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(hollow.m_pTransformCom->Get_State(STATE::LOOK),  matSteer)));
	hollow.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(hollow.m_pTransformCom->Get_State(STATE::RIGHT), matSteer)));

	if (m_bRunning && fDist <= fHollow_RunThreshold)
	{
		m_bRunning = false;
		hollow.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::WALK_FORWARD), true);
		m_fPrevProgress = -1.f;
	}
	else if (!m_bRunning && fDist > fHollow_RunThreshold + 2.f)
	{
		m_bRunning = true;
		hollow.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::RUN_FORWARD), true);
		m_fPrevProgress = -1.f;
	}
}

// ─── Attack ──────────────────────────────────────────────────────────────────

void CHollowState_Attack::Enter(CHollow& hollow)
{
	if (const HOLLOW_ATTACK* pAtk = Find_Attack(m_iAnimIndex))
	{
		m_fSteerStart = pAtk->fSteerStart;
		m_fSteerEnd   = pAtk->fSteerEnd;
		m_fHitStart   = pAtk->fHitStart;
		m_fHitEnd     = pAtk->fHitEnd;
	}
	hollow.m_pModelCom->Set_Animation(m_iAnimIndex, false);

	float3_t vPos;
	XMStoreFloat3(&vPos, hollow.m_pTransformCom->Get_State(STATE::POSITION));

	if (hollow.m_eVariant == CHollow::VARIANT::BOW)
	{
		/* 활 공격 개시 = 활시위 당기는 소리 (3D 원샷) */
		CGameInstance::Get().Play_Sound_3D_OneShot(TEXT("SE_bow-stance1"), vPos, 1.f, fHollow_VoiceMin, fHollow_VoiceMax);
	}
	else
	{
		/* 근접 공격 개시 기합 (v_attack1~4 랜덤, 3D 원샷) */
		tchar_t szTag[32] = {};
		swprintf_s(szTag, TEXT("Chr_c2500_attack%d"), 1 + rand() % 4);
		CGameInstance::Get().Play_Sound_3D_OneShot(szTag, vPos, 1.f, fHollow_VoiceMin, fHollow_VoiceMax);
	}
}

void CHollowState_Attack::Update(CHollow& hollow, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = hollow.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	const f32_t fProgress = hollow.m_pModelCom->Get_CurrentAnimProgress();

	if (hollow.m_pTargetTransformCom && fProgress >= m_fSteerStart && fProgress <= m_fSteerEnd)
	{
		const f32_t fAngle = hollow.m_pTransformCom->Compute_SignedAngleToTarget(hollow.m_pTargetTransformCom);
		f32_t fSteer = max(-fHollow_AttackSteerSpeed * fTimeDelta, min(fHollow_AttackSteerSpeed * fTimeDelta, fAngle));
		matrix_t matSteer = XMMatrixRotationY(XMConvertToRadians(fSteer));
		hollow.m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(hollow.m_pTransformCom->Get_State(STATE::LOOK),  matSteer)));
		hollow.m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(hollow.m_pTransformCom->Get_State(STATE::RIGHT), matSteer)));
	}

	if (hollow.m_eVariant == CHollow::VARIANT::BOW)
	{
		if (!m_bHasHit && fProgress >= fHollow_BowFireProgress && hollow.m_pTargetTransformCom)
		{
			matrix_t matWorld     = XMLoadFloat4x4(hollow.m_pTransformCom->Get_WorldMatrixPtr());
			matrix_t matArrowBone = hollow.m_pModelCom->Get_BoneMatrix("arrow") * matWorld;

			vector_t vSpawnPos  = matArrowBone.r[3];
			vector_t vTargetPos = hollow.m_pTargetTransformCom->Get_State(STATE::POSITION)
				+ XMVectorSet(0.f, fHollow_TargetChestHeight, 0.f, 0.f);

			hollow.Fire_Arrow(vSpawnPos, vTargetPos, fHollow_BowArrowDamage);
			m_bHasHit = true;

			/* 활시위 놓는 소리 (3D 원샷) */
			float3_t vShotPos;
			XMStoreFloat3(&vShotPos, hollow.m_pTransformCom->Get_State(STATE::POSITION));
			CGameInstance::Get().Play_Sound_3D_OneShot(TEXT("SE_bow-shot1"), vShotPos, 1.f, fHollow_VoiceMin, fHollow_VoiceMax);
		}
	}
	else
	{
		const bool_t bInHitWindow = fProgress >= m_fHitStart && fProgress <= m_fHitEnd && m_fHitEnd > 0.f;
		hollow.m_bAttackColliderActive = bInHitWindow;

		if (!m_bHasHit && bInHitWindow)
		{
			CGameInstance::Get().Add_HitBox(hollow.m_pAttackColliderCom, &hollow, ETOI(TEAM::ENEMY), fHollow_AttackDamage,
				[this](CGameObject*) { m_bHasHit = true; });
		}
	}

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(hollow.m_pTransformCom->Get_WorldMatrixPtr()));
	hollow.Move_WithCollision(vWorldDelta);
	hollow.Update_Ground(fTimeDelta);

	if (bFinished)
	{
		hollow.m_fAttackCooldown = fHollow_AttackCooldownTime;
		hollow.Change_State(make_unique<CHollowState_Idle>());
		return;
	}
}

bool_t CHollowState_Attack::Can_Be_Parried(CHollow& hollow) const
{
	if (m_fHitEnd <= 0.f)
		return false;

	return hollow.m_pModelCom->Get_CurrentAnimProgress() <= m_fHitEnd;
}

// ─── Hit ─────────────────────────────────────────────────────────────────────

void CHollowState_Hit::Enter(CHollow& hollow)
{
	constexpr uint32_t hitAnims[] = {
		ETOUI(STATE_ENUM::HIT),
		ETOUI(STATE_ENUM::HIT_2),
		ETOUI(STATE_ENUM::HIT_3),
	};
	hollow.m_isAggro = true;
	hollow.m_pModelCom->Set_Animation(hitAnims[rand() % _countof(hitAnims)], false);
}

void CHollowState_Hit::Update(CHollow& hollow, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = hollow.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(hollow.m_pTransformCom->Get_WorldMatrixPtr()));
	hollow.Move_WithCollision(vWorldDelta);
	hollow.Update_Ground(fTimeDelta);

	if (bFinished)
	{
		hollow.Change_State(make_unique<CHollowState_Idle>());
		return;
	}
}

// ─── Death ───────────────────────────────────────────────────────────────────

void CHollowState_Death::Enter(CHollow& hollow)
{
	constexpr uint32_t deathAnims[] = {
		ETOUI(STATE_ENUM::DEATH),
		ETOUI(STATE_ENUM::DEATH_2),
		ETOUI(STATE_ENUM::DEATH_3),
		ETOUI(STATE_ENUM::DEATH_4),
		ETOUI(STATE_ENUM::DEATH_5),
	};
	hollow.m_isDead = true;
	uint32_t iAnim = (m_iAnimIndex >= 0) ? static_cast<uint32_t>(m_iAnimIndex) : deathAnims[rand() % _countof(deathAnims)];
	hollow.m_pModelCom->Set_Animation(iAnim, false);

	/* 사망 음성 (v_dead1~4 랜덤, 3D 원샷) */
	tchar_t szDeathTag[32] = {};
	swprintf_s(szDeathTag, TEXT("Chr_c2500_dead%d"), 1 + rand() % 4);

	float3_t vDeathPos;
	XMStoreFloat3(&vDeathPos, hollow.m_pTransformCom->Get_State(STATE::POSITION));
	CGameInstance::Get().Play_Sound_3D_OneShot(szDeathTag, vDeathPos, 1.f, fHollow_VoiceMin, fHollow_VoiceMax);

	/* execution death: spill blood at the body */
	if (iAnim == ETOUI(STATE_ENUM::BACKSTAB_DEATH) || iAnim == ETOUI(STATE_ENUM::FRONTSTAB_DEATH))
	{
		float3_t vBodyPos;
		XMStoreFloat3(&vBodyPos, hollow.m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 1.f, 0.f, 0.f));
		Spawn_BloodEffect(vBodyPos);
	}
}

void CHollowState_Death::Update(CHollow& hollow, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	hollow.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(hollow.m_pTransformCom->Get_WorldMatrixPtr()));
	hollow.Move_WithCollision(vWorldDelta);
	hollow.Update_Ground(fTimeDelta);
}

// ─── Moan ────────────────────────────────────────────────────────────────────

void CHollowState_Moan::Enter(CHollow& hollow)
{
	hollow.m_pModelCom->Set_Animation(hollow.m_iMoanAnim, true);
}

void CHollowState_Moan::Update(CHollow& hollow, f32_t fTimeDelta)
{
	hollow.m_pModelCom->Play_Animation(fTimeDelta);
	hollow.Update_Ground(fTimeDelta);
}

// ─── BackstabHit ─────────────────────────────────────────────────────────────

void CHollowState_BackstabHit::Enter(CHollow& hollow)
{
	hollow.m_isAggro = true;
	hollow.m_pModelCom->Set_Animation(m_iAnimIndex, false);
}

void CHollowState_BackstabHit::Update(CHollow& hollow, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = hollow.m_pModelCom->Play_Animation(fTimeDelta * m_fSpeedMul, &vRootMotionDelta);

	/* Spawn blood once, at the hit moment of the execution animation. */
	if (!m_isBloodSpawned)
	{
		m_fElapsed += fTimeDelta * m_fSpeedMul;
		if (m_fElapsed >= m_fBloodTime)
		{
			float3_t vBodyPos;
			XMStoreFloat3(&vBodyPos, hollow.m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 1.f, 0.f, 0.f));
			Spawn_BloodEffect(vBodyPos);
			m_isBloodSpawned = true;
		}
	}

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(hollow.m_pTransformCom->Get_WorldMatrixPtr()));
	hollow.Move_WithCollision(vWorldDelta);
	hollow.Update_Ground(fTimeDelta * m_fSpeedMul);

	/* 치명 처형: HIT가 넘어지는 지점에 도달하면 (다시 일어서기 전에) DEATH 애니로 전환 */
	if (m_iDeathAnimOnHit >= 0 &&
		hollow.m_pModelCom->Get_CurrentAnimProgress() >= fHollow_ExecDeathTransition)
	{
		hollow.Change_State(make_unique<CHollowState_Death>(m_iDeathAnimOnHit));
		return;
	}

	if (bFinished)
		hollow.Change_State(make_unique<CHollowState_Idle>());
}

// ─── Parried ─────────────────────────────────────────────────────────────────

void CHollowState_Parried::Enter(CHollow& hollow)
{
	hollow.m_isAggro = true;
	hollow.m_bRiposteReady = true;
	hollow.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::CAN_PARRY), false);
}

void CHollowState_Parried::Update(CHollow& hollow, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = hollow.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(hollow.m_pTransformCom->Get_WorldMatrixPtr()));
	hollow.Move_WithCollision(vWorldDelta);
	hollow.Update_Ground(fTimeDelta);

	if (bFinished)
	{
		hollow.m_fAttackCooldown = fHollow_AttackCooldownTime;
		hollow.Change_State(make_unique<CHollowState_Idle>());
	}
}

void CHollowState_Parried::Exit(CHollow& hollow)
{
	hollow.m_bRiposteReady = false;
}

// ─── GuardRecoil ─────────────────────────────────────────────────────────────

void CHollowState_GuardRecoil::Enter(CHollow& hollow)
{
	hollow.m_isAggro = true;
	hollow.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::GUARD_RECOIL), false);
}

void CHollowState_GuardRecoil::Update(CHollow& hollow, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = hollow.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(hollow.m_pTransformCom->Get_WorldMatrixPtr()));
	hollow.Move_WithCollision(vWorldDelta);
	hollow.Update_Ground(fTimeDelta);

	if (bFinished)
	{
		hollow.m_fAttackCooldown = fHollow_AttackCooldownTime;
		hollow.Change_State(make_unique<CHollowState_Idle>());
	}
}

NS_END
