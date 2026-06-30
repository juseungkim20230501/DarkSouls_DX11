#include "Asylum_Demon_States.h"
#include "GameInstance.h"

NS_BEGIN(Client)

using STATE_ENUM = CAsylum_Demon::ASYLUM_DEMON_STATE;

// ─── Idle ────────────────────────────────────────────────────────────────────

void CState_Idle::Enter(CAsylum_Demon& boss)
{
	boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::IDLE), true);
}

void CState_Idle::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	boss.m_pModelCom->Play_Animation(fTimeDelta);
	boss.Update_Ground();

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
	if (fDist <= fBoss_AttackRange && boss.m_fAttackCooldown <= 0.f)
	{
		boss.Change_State(make_unique<CState_Attack>(g_BossAttacks[rand() % _countof(g_BossAttacks)]));
		return;
	}
	if (fDist > fBoss_AttackRange)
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
	const float    fTotalAngle = m_fTotalAngle;
	const float4_t vStartLook  = m_vStartLook;
	const float4_t vStartRight = m_vStartRight;

	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	boss.m_pModelCom->Clear_RootBoneRotation();
	float    fProgress = boss.m_pModelCom->Get_CurrentAnimProgress();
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
		boss.m_pModelCom->Skip_Blend();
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
	boss.m_pTransformCom->Set_State(STATE::POSITION, boss.m_pTransformCom->Get_State(STATE::POSITION) + vWorldDelta);
	boss.Update_Ground();

	if (!boss.m_pTargetTransformCom)
	{
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}

	const float fDist  = boss.m_pTransformCom->Compute_DistanceToTarget(boss.m_pTargetTransformCom);
	const float fAngle = boss.m_pTransformCom->Compute_SignedAngleToTarget(boss.m_pTargetTransformCom);

	if (fDist <= fBoss_AttackRange || fabsf(fAngle) > 90.f)
	{
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}

	float fSteer = max(-fBoss_SteerSpeed * fTimeDelta, min(fBoss_SteerSpeed * fTimeDelta, fAngle));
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

// ─── Attack ──────────────────────────────────────────────────────────────────

void CState_Attack::Enter(CAsylum_Demon& boss)
{
	boss.m_pModelCom->Set_Animation(m_iAnimIndex, false);
}

void CState_Attack::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(boss.m_pTransformCom->Get_WorldMatrixPtr()));
	boss.m_pTransformCom->Set_State(STATE::POSITION, boss.m_pTransformCom->Get_State(STATE::POSITION) + vWorldDelta);
	boss.Update_Ground();

	if (bFinished)
	{
		boss.m_fAttackCooldown = fBoss_AttackCooldownTime;
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}
}

// ─── Appear ──────────────────────────────────────────────────────────────────

void CState_Appear::Enter(CAsylum_Demon& boss)
{
	boss.m_pModelCom->Set_Animation(ETOUI(STATE_ENUM::APPEAR), false);
}

void CState_Appear::Update(CAsylum_Demon& boss, f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	bool_t bFinished = boss.m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta);

	vector_t vWorldDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(boss.m_pTransformCom->Get_WorldMatrixPtr()));
	boss.m_pTransformCom->Set_State(STATE::POSITION, boss.m_pTransformCom->Get_State(STATE::POSITION) + vWorldDelta);
	boss.Update_Ground();

	if (bFinished)
	{
		boss.Change_State(make_unique<CState_Idle>());
		return;
	}
}

NS_END
