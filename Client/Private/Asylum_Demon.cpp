#include "Asylum_Demon_States.h"

#include "GameInstance.h"
#include "Player.h"
#include "HUD_Boss_Gauge.h"
#include "Effect_Particle.h"
#include "Camera_Player.h"

namespace
{
	constexpr f32_t fBossMaxHP = 800.f;
}

CAsylum_Demon::CAsylum_Demon(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject{ pDevice, pContext }
{
}

CAsylum_Demon::CAsylum_Demon(const CAsylum_Demon& Prototype)
	: CGameObject{ Prototype }
{
}

CAsylum_Demon::~CAsylum_Demon()
{
}

uint32_t CAsylum_Demon::Get_NumAnimations() const
{
	return m_pModelCom->Get_NumAnimations();
}

uint32_t CAsylum_Demon::Get_CurrentAnimIndex() const
{
	return m_pModelCom->Get_CurrentAnimIndex();
}

const char_t* CAsylum_Demon::Get_AnimationName(uint32_t iAnimIndex) const
{
	return m_pModelCom->Get_AnimationName(iAnimIndex);
}

void CAsylum_Demon::Set_AnimationIndex(uint32_t iAnimIndex)
{
	m_pModelCom->Set_Animation(iAnimIndex, true);
}

HRESULT CAsylum_Demon::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CAsylum_Demon::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (pArg)
	{
		const ASYLUMDEMON_DESC* pDesc = static_cast<const ASYLUMDEMON_DESC*>(pArg);

		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	m_pModelCom->Set_RootMotionBone("c2232 Armature <Asylum Demon>");

	Compute_AppearFallY();

	m_pCurrentState = make_unique<CState_Idle>();
	//m_pCurrentState = make_unique<CState_LookUp>();
	m_pCurrentState->Enter(*this);

	return S_OK;
}

void CAsylum_Demon::Trigger_Appear()
{
	if (m_isMeeting)
		return;

	m_isMeeting = true;
	Change_State(make_unique<CState_Appear>());

	if (m_pHPGauge)
		m_pHPGauge->Set_Visible(true);
}

f32_t CAsylum_Demon::Get_HPRatio() const
{
	return m_fHP / fBossMaxHP;
}

void CAsylum_Demon::Set_HPGauge(shared_ptr<CHUD_Boss_Gauge> pHPGauge)
{
	m_pHPGauge = pHPGauge;

	if (m_pHPGauge)
		m_pHPGauge->Set_FillRatio(m_fHP / fBossMaxHP);
}

void CAsylum_Demon::Trigger_LookUp()
{
	if (m_pHPGauge)
		m_pHPGauge->Set_Visible(false);

	Change_State(make_unique<CState_LookUp>());
}

void CAsylum_Demon::Show_HPGauge()
{
	if (m_pHPGauge)
		m_pHPGauge->Set_Visible(true);
}

void CAsylum_Demon::Priority_Update(f32_t fTimeDelta)
{
	if (!m_isDead)
		CGameInstance::Get().Add_Collider(m_pTransformCom, m_pBodyColliderCom->Get_HorizontalRadius(), m_pBodyColliderCom->Get_VerticalHalfHeight());
}

void CAsylum_Demon::Update(f32_t fTimeDelta)
{
	m_pPendingDestroy.reset();
	m_bAttackColliderActive = false;

	if (!m_isMeeting && CGameInstance::Get().Get_DIKeyState(DIK_8) & 0x80)
		Trigger_Appear();

	m_fAttackCooldown = max(0.f, m_fAttackCooldown - fTimeDelta);

	if (m_pCurrentState)
		m_pCurrentState->Update(*this, fTimeDelta);

	Update_Collider();

	if (!m_isDead)
	{
		auto OnHit = [this](f32_t fDamage, CGameObject* pAttacker, float3_t vHitPos)
		{
			Spawn_BloodEffect(vHitPos);
			Take_Damage(fDamage);

			auto pPlayer = dynamic_cast<CPlayer*>(pAttacker);
			if (pPlayer && pPlayer->Is_FallAttacking())
			{
				m_isMeeting = true;
				Change_State(make_unique<CState_LandingHit>());
			}
		};

		CGameInstance::Get().Add_HurtBox(m_pBodyColliderCom, this, ETOI(TEAM::ENEMY), OnHit);
		CGameInstance::Get().Add_HurtBox(m_pHeadColliderCom, this, ETOI(TEAM::ENEMY), OnHit);
	}
}

void CAsylum_Demon::Take_Damage(f32_t fDamage)
{
	if (m_isDead)
		return;

	m_fHP = max(0.f, m_fHP - fDamage);

	if (m_pHPGauge)
		m_pHPGauge->Set_FillRatio(m_fHP / fBossMaxHP);

	if (m_fHP <= 0.f)
	{
		m_isDead = true;
		if (m_pHPGauge)
			m_pHPGauge->Set_Visible(false);
		Change_State(make_unique<CState_Death>());
	}
	else
	{
		/* 피격 신음 (damage1/2/3 랜덤) — 마지막 일격은 사망 포효가 대신하므로 제외 */
		const wchar_t* pDamageTags[] = { TEXT("Chr_c2232_damage1"), TEXT("Chr_c2232_damage2"), TEXT("Chr_c2232_damage3") };
		CGameInstance::Get().Play_Sound(pDamageTags[rand() % 3], 1.f);
	}

#ifdef _DEBUG
	wchar_t buf[128];
	swprintf_s(buf, L"[BOSS] 피격 | 데미지=%.1f | 남은 HP=%.1f\n", fDamage, m_fHP);
	OutputDebugStringW(buf);
#endif
}

float3_t CAsylum_Demon::Get_HeadPosition() const
{
	return m_pHeadColliderCom->Get_Position();
}

float3_t CAsylum_Demon::Get_LockOnPosition()
{
	constexpr f32_t fLockOnHeight = 2.f;

	float3_t vPoint{};
	XMStoreFloat3(&vPoint, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, fLockOnHeight, 0.f, 0.f));
	return vPoint;
}

void CAsylum_Demon::Change_State(unique_ptr<IBossState> pNewState)
{
	if (m_pCurrentState) m_pCurrentState->Exit(*this);
	m_pPendingDestroy = move(m_pCurrentState);
	m_pCurrentState   = move(pNewState);
	if (m_pCurrentState) m_pCurrentState->Enter(*this);
}

void CAsylum_Demon::Shake_Camera(f32_t fIntensity, f32_t fDuration)
{
	if (m_pCamera)
		m_pCamera->Start_Shake(fIntensity, fDuration);
}

void CAsylum_Demon::Update_Ground(f32_t fTimeDelta)
{
	constexpr f32_t fStepHeight = 0.5f;
	constexpr f32_t fGroundSnapSpeed = 12.f;
	constexpr f32_t fHardSnapDistance = 0.2f;

	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vGroundCheckOrigin = vPos + XMVectorSet(0.f, fStepHeight, 0.f, 0.f);
	f32_t    fGroundHitDistance = {};

	if (m_pCollisionCom->Raycast(vGroundCheckOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), 2.f * fStepHeight + 0.01f, &fGroundHitDistance))
	{
		f32_t fTargetY  = XMVectorGetY(vGroundCheckOrigin) - fGroundHitDistance;
		f32_t fCurrentY = XMVectorGetY(vPos);
		f32_t fGap      = fTargetY - fCurrentY;

		f32_t fNewY = (fabsf(fGap) > fHardSnapDistance)
			? fTargetY
			: fCurrentY + fGap * min(1.f, fGroundSnapSpeed * fTimeDelta);

		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetY(vPos, fNewY));
	}
}

bool_t CAsylum_Demon::Check_Wall(fvector_t vMoveDir, f32_t fMoveDistance)
{
	constexpr f32_t fWallCheckHeightLow  = 0.5f;
	constexpr f32_t fWallCheckHeightHigh = 3.5f;
	constexpr f32_t fWallStopMargin      = 1.5f;
	constexpr f32_t fHalfBodyWidth       = 1.5f;

	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vSideDir = XMVector3Normalize(XMVector3Cross(XMVectorSet(0.f, 1.f, 0.f, 0.f), vMoveDir));
	f32_t fCheckDistance = fMoveDistance + fWallStopMargin;
	f32_t fHitDistance = {};

	const vector_t vProbeOffsets[3] = {
		XMVectorZero(),
		vSideDir *  fHalfBodyWidth,
		vSideDir * -fHalfBodyWidth,
	};

	for (const auto& vOff : vProbeOffsets)
	{
		bool_t bHitLow  = m_pCollisionCom->Raycast(vPos + vOff + XMVectorSet(0.f, fWallCheckHeightLow,  0.f, 0.f), vMoveDir, fCheckDistance, &fHitDistance);
		bool_t bHitHigh = m_pCollisionCom->Raycast(vPos + vOff + XMVectorSet(0.f, fWallCheckHeightHigh, 0.f, 0.f), vMoveDir, fCheckDistance, &fHitDistance);

		if (bHitLow && bHitHigh)
			return true;
	}

	return false;
}

void CAsylum_Demon::Move_WithCollision(fvector_t vWorldDelta)
{
	vector_t vMoveDelta2D = XMVectorSetY(vWorldDelta, 0.f);
	f32_t fMoveDistance = XMVectorGetX(XMVector3Length(vMoveDelta2D));

	vector_t vCurPos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vProposedPos = vCurPos + vWorldDelta;

	bool_t bBlocked = fMoveDistance > 0.0001f &&
		(Check_Wall(XMVector3Normalize(vMoveDelta2D), fMoveDistance) ||
		 CGameInstance::Get().Check_Collision(m_pTransformCom, vProposedPos, m_pBodyColliderCom->Get_HorizontalRadius(), m_pBodyColliderCom->Get_VerticalHalfHeight()));

	vector_t vFinalDelta = bBlocked
		? XMVectorSetY(XMVectorZero(), XMVectorGetY(vWorldDelta))
		: vWorldDelta;

	m_pTransformCom->Set_State(STATE::POSITION, vCurPos + vFinalDelta);
}

void CAsylum_Demon::Update_Collider()
{
	matrix_t matWorld = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr());

	matrix_t matWeaponBone = m_pModelCom->Get_BoneMatrix("R_weapon");
	m_pAttackColliderCom->Update(matWeaponBone * matWorld);

	matrix_t matHeadBone = m_pModelCom->Get_BoneMatrix("Head");
	m_pHeadColliderCom->Update(matHeadBone * matWorld);

	m_pBodyColliderCom->Update(matWorld);
}

void CAsylum_Demon::Compute_AppearFallY()
{
	m_pModelCom->Set_Animation(ETOUI(ASYLUM_DEMON_STATE::APPEAR), false);

	constexpr f32_t fDryRunStep = 1.f / 60.f;
	bool_t   bDryRunFinished = false;
	uint32_t iSafety = 0;

	while (!bDryRunFinished && iSafety++ < 10000)
	{
		vector_t vDelta{};
		bDryRunFinished = m_pModelCom->Play_Animation(fDryRunStep, &vDelta);
		m_fAppearFallY += XMVectorGetY(vDelta);
	}
}

void CAsylum_Demon::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

#ifdef _DEBUG
	if (m_bAttackColliderActive)
		CGameInstance::Get().Add_DebugComponent(m_pAttackColliderCom);
	CGameInstance::Get().Add_DebugComponent(m_pHeadColliderCom);
	CGameInstance::Get().Add_DebugComponent(m_pBodyColliderCom);
#endif // _DEBUG
}

HRESULT CAsylum_Demon::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_NormalTexture", i, TEXTURE::NORMAL, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_SpecularTexture", i, TEXTURE::SPECULAR, 0)))
			m_pShaderCom->Bind_Texture("g_SpecularTexture", nullptr);

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		if (m_isDissolving)
		{
			if (FAILED(m_pShaderCom->Bind_RawValue("g_fDissolveAmount", &m_fDissolveAmount, sizeof(f32_t))))
				return E_FAIL;

			if (FAILED(m_pShaderCom->Begin(1)))
				return E_FAIL;
		}
		else if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CAsylum_Demon::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Asylum_Demon"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Attack_Collider_OBB */
	CBounding_OBB::BOUNDING_OBB_DESC OBBDesc{};
	OBBDesc.vSize = float3_t(1.8f, 1.3f, 1.3f);
	OBBDesc.vCenter = float3_t(-3.7f, 0.f, 0.f);
	OBBDesc.vDegree = float3_t(0.f, 0.f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_OBB"),
		TEXT("Com_Attack_Collider_OBB"), m_pAttackColliderCom, &OBBDesc)))
		return E_FAIL;

	/* For. Com_Body_Collider_OBB */
	OBBDesc.vSize = float3_t(4.f, 3.f, 2.8f);
	OBBDesc.vCenter = float3_t(0.f, OBBDesc.vSize.y * 0.5f, 0.2f);
	OBBDesc.vDegree = float3_t(0.f, 0.f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_OBB"),
		TEXT("Com_Body_Collider_OBB"), m_pBodyColliderCom, &OBBDesc)))
		return E_FAIL;

	/* For. Com_Head_Collider_Sphere */
	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc{};
	SphereDesc.vCenter = float3_t(0.f, 0.f, 0.f);
	SphereDesc.fRadius = 0.8f;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Head_Collider_Sphere"), m_pHeadColliderCom, &SphereDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CAsylum_Demon::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CAsylum_Demon> CAsylum_Demon::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto	pInstance = unique_ptr<CAsylum_Demon>(new CAsylum_Demon(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created : CAsylum_Demon");

	return move(pInstance);
}

shared_ptr<CPrototype> CAsylum_Demon::Clone(void* pArg)
{
	auto	pInstance = shared_ptr<CAsylum_Demon>(new CAsylum_Demon(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CAsylum_Demon");

	return pInstance;
}
