#include "Hollow_States.h"

#include "GameInstance.h"
#include "Collision.h"
#include "HUD_Monster_Gauge.h"
#include "Arrow.h"
#include "Effect_Particle.h"

namespace
{
	constexpr f32_t fHollowMaxHP = 120.f;
	constexpr f32_t fGaugeShowDuration = 3.f;
	constexpr uint32_t iArrowPoolSize = 7;
	constexpr f32_t fBackstabDamage = 80.f;
	constexpr f32_t fFrontstabDamage = 100.f;
}

CHollow::CHollow(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject{ pDevice, pContext }
{
}

CHollow::CHollow(const CHollow& Prototype)
	: CGameObject{ Prototype }
{
}

CHollow::~CHollow()
{
}

uint32_t CHollow::Get_NumAnimations() const
{
	return m_pModelCom->Get_NumAnimations();
}

uint32_t CHollow::Get_CurrentAnimIndex() const
{
	return m_pModelCom->Get_CurrentAnimIndex();
}

const char_t* CHollow::Get_AnimationName(uint32_t iAnimIndex) const
{
	return m_pModelCom->Get_AnimationName(iAnimIndex);
}

void CHollow::Set_AnimationIndex(uint32_t iAnimIndex)
{
	m_pModelCom->Set_Animation(iAnimIndex, true);
}

HRESULT CHollow::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHollow::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (pArg)
	{
		const HOLLOW_DESC* pDesc = static_cast<const HOLLOW_DESC*>(pArg);
		// Mesh 0,1=Body  2=knife  3=club  4=bow

		m_eVariant = pDesc->eVariant;

		if (pDesc->eVariant == VARIANT::NORMAL)
			m_iMeshMask = 0b00011; // 0,1	  (body)
		else if (pDesc->eVariant == VARIANT::KNIFE)
			m_iMeshMask = 0b00111; // 0,1,2   (body + knife)
		else if (pDesc->eVariant == VARIANT::CLUB)
			m_iMeshMask = 0b01011; // 0,1,3   (body + club)
		else if (pDesc->eVariant == VARIANT::BOW)
			m_iMeshMask = 0b10011; // 0,1,4   (body + bow)

		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));

		m_iMoanAnim = ETOUI(pDesc->eMoanAnim);
	}

	if (m_eVariant == VARIANT::BOW)
	{
		if (FAILED(Ready_Arrows()))
			return E_FAIL;
	}

	m_pModelCom->Set_RootMotionBone("c2500 Armature <Hollow>");

	if (m_eVariant == VARIANT::NORMAL)
		m_pCurrentState = make_unique<CHollowState_Moan>();
	else
		m_pCurrentState = make_unique<CHollowState_Idle>();

	m_pCurrentState->Enter(*this);

	return S_OK;
}

void CHollow::Priority_Update(f32_t fTimeDelta)
{
	if (!m_isDead)
		CGameInstance::Get().Add_Collider(m_pTransformCom, m_pBodyColliderCom->Get_HorizontalRadius(), m_pBodyColliderCom->Get_VerticalHalfHeight());
}

void CHollow::Update(f32_t fTimeDelta)
{
	m_pPendingDestroy.reset();
	m_bAttackColliderActive = false;

	m_fAttackCooldown = max(0.f, m_fAttackCooldown - fTimeDelta);
	m_fGaugeShowTimer = max(0.f, m_fGaugeShowTimer - fTimeDelta);

	if (m_pCurrentState)
		m_pCurrentState->Update(*this, fTimeDelta);

	Update_Collider();
	Update_HPGauge(fTimeDelta);

	if (!m_isDead)
	{
		CGameInstance::Get().Add_HurtBox(m_pBodyColliderCom, this, ETOI(TEAM::ENEMY),
			[this](f32_t fDamage, CGameObject*, float3_t vHitPos) { Spawn_BloodEffect(vHitPos); Take_Damage(fDamage); });
	}
}

void CHollow::Update_HPGauge(f32_t fTimeDelta)
{
	if (!m_pHPGauge)
		return;

	m_pHPGauge->Update(fTimeDelta);

	bool_t bShow = !m_isDead && (m_isLockedOn || m_fGaugeShowTimer > 0.f);

	float2_t vScreenPos{};
	if (bShow && CGameInstance::Get().World_To_Screen(Get_LockOnPosition(), vScreenPos))
	{
		m_pHPGauge->Set_Anchor(vScreenPos.x, vScreenPos.y);
		m_pHPGauge->Set_FillRatio(Get_HPRatio());
		m_pHPGauge->Set_Visible(true);
	}
	else
	{
		m_pHPGauge->Set_Visible(false);
	}
}

float3_t CHollow::Get_LockOnPosition()
{
	constexpr f32_t fLockOnHeight = 1.f;

	float3_t vPoint{};
	XMStoreFloat3(&vPoint, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, fLockOnHeight, 0.f, 0.f));
	return vPoint;
}

f32_t CHollow::Get_HPRatio() const
{
	return m_fHP / fHollowMaxHP;
}

void CHollow::Take_Damage(f32_t fDamage)
{
	if (m_isDead)
		return;

	m_fHP = max(0.f, m_fHP - fDamage);
	m_fGaugeShowTimer = fGaugeShowDuration;

#ifdef _DEBUG
	wchar_t buf[128];
	swprintf_s(buf, L"[HOLLOW] 피격 | 데미지=%.1f | 남은 HP=%.1f\n", fDamage, m_fHP);
	OutputDebugStringW(buf);
#endif

	if (m_fHP <= 0.f)
		Change_State(make_unique<CHollowState_Death>());
	else
		Change_State(make_unique<CHollowState_Hit>());
}

void CHollow::Trigger_Backstab()
{
	if (m_isDead)
		return;

	m_fHP = max(0.f, m_fHP - fBackstabDamage);
	m_fGaugeShowTimer = fGaugeShowDuration;

	if (m_fHP <= 0.f)
	{
		/* 치명이어도 즉시 DEATH로 가지 않고 HIT(뒤로 넘어짐)를 먼저 재생 후 DEATH로 전환.
		   HP가 0이므로 재피격으로 랜덤 사망이 끼어들지 않게 즉시 사망 처리 */
		m_isDead = true;
		Change_State(make_unique<CHollowState_BackstabHit>(
			ETOUI(HOLLOW_STATE::BACKSTAB_HIT), 0.75f, 0.4f, ETOUI(HOLLOW_STATE::BACKSTAB_DEATH)));
	}
	else
		Change_State(make_unique<CHollowState_BackstabHit>());
}

bool_t CHollow::Can_Be_Parried()
{
	if (m_isDead || !m_pCurrentState)
		return false;

	return m_pCurrentState->Can_Be_Parried(*this);
}

void CHollow::Trigger_Parry()
{
	if (m_isDead)
		return;

	Change_State(make_unique<CHollowState_Parried>());
}

void CHollow::Trigger_Frontstab()
{
	if (m_isDead)
		return;

	m_fHP = max(0.f, m_fHP - fFrontstabDamage);
	m_fGaugeShowTimer = fGaugeShowDuration;

	if (m_fHP <= 0.f)
	{
		/* 치명이어도 즉시 DEATH로 가지 않고 HIT(앞으로 고꾸라짐)를 먼저 재생 후 DEATH로 전환 */
		m_isDead = true;
		Change_State(make_unique<CHollowState_BackstabHit>(
			ETOUI(HOLLOW_STATE::FRONTSTAB_HIT), 0.92f, 0.4f, ETOUI(HOLLOW_STATE::FRONTSTAB_DEATH)));
	}
	else
		Change_State(make_unique<CHollowState_BackstabHit>(ETOUI(HOLLOW_STATE::FRONTSTAB_HIT), 0.92f));
}

void CHollow::Trigger_GuardRecoil()
{
	if (m_isDead)
		return;

	Change_State(make_unique<CHollowState_GuardRecoil>());
}

void CHollow::Set_CollisionCom(shared_ptr<CCollision> pCollision)
{
	m_pCollisionCom = pCollision;

	for (const auto& pArrow : m_pArrows)
		pArrow->Set_CollisionCom(pCollision);
}

bool_t CHollow::Fire_Arrow(fvector_t vStartPos, fvector_t vTargetPos, f32_t fDamage)
{
	for (const auto& pArrow : m_pArrows)
	{
		if (!pArrow->Is_Active())
		{
			pArrow->Fire(vStartPos, vTargetPos, fDamage);
			return true;
		}
	}

	return false;
}

void CHollow::Change_State(unique_ptr<IHollowState> pNewState)
{
	if (m_pCurrentState) m_pCurrentState->Exit(*this);
	m_pPendingDestroy = move(m_pCurrentState);
	m_pCurrentState   = move(pNewState);
	if (m_pCurrentState) m_pCurrentState->Enter(*this);
}

void CHollow::Update_Ground(f32_t fTimeDelta)
{
	if (!m_pCollisionCom)
		return;

	constexpr f32_t fStepHeight = 0.5f;
	constexpr f32_t fGroundSnapSpeed = 12.f;
	constexpr f32_t fProbeRange = 2.f * fStepHeight + 0.5f;

	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vGroundCheckOrigin = vPos + XMVectorSet(0.f, fStepHeight, 0.f, 0.f);
	f32_t    fGroundHitDistance = {};

	if (m_pCollisionCom->Raycast(vGroundCheckOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), fProbeRange, &fGroundHitDistance))
	{
		f32_t fTargetY  = XMVectorGetY(vGroundCheckOrigin) - fGroundHitDistance;
		f32_t fCurrentY = XMVectorGetY(vPos);

		f32_t fNewY = fCurrentY + (fTargetY - fCurrentY) * min(1.f, fGroundSnapSpeed * fTimeDelta);

		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetY(vPos, fNewY));
	}
}

void CHollow::Move_WithCollision(fvector_t vWorldDelta)
{
	constexpr f32_t fWallCheckHeightLow  = 0.3f;
	constexpr f32_t fWallCheckHeightHigh = 1.3f;
	constexpr f32_t fWallStopMargin      = 0.5f;

	vector_t vMoveDelta2D = XMVectorSetY(vWorldDelta, 0.f);
	f32_t fMoveDistance = XMVectorGetX(XMVector3Length(vMoveDelta2D));

	vector_t vCurPos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vProposedPos = vCurPos + vWorldDelta;

	bool_t bBlocked = false;

	if (fMoveDistance > 0.0001f)
	{
		if (m_pCollisionCom)
		{
			vector_t vMoveDir = XMVector3Normalize(vMoveDelta2D);
			f32_t fCheckDistance = fMoveDistance + fWallStopMargin;
			f32_t fHitDistance = {};

			bool_t bHitLow  = m_pCollisionCom->Raycast(vCurPos + XMVectorSet(0.f, fWallCheckHeightLow,  0.f, 0.f), vMoveDir, fCheckDistance, &fHitDistance);
			bool_t bHitHigh = m_pCollisionCom->Raycast(vCurPos + XMVectorSet(0.f, fWallCheckHeightHigh, 0.f, 0.f), vMoveDir, fCheckDistance, &fHitDistance);

			bBlocked = bHitLow && bHitHigh;
		}

		if (!bBlocked)
			bBlocked = CGameInstance::Get().Check_Collision(m_pTransformCom, vProposedPos, m_pBodyColliderCom->Get_HorizontalRadius(), m_pBodyColliderCom->Get_VerticalHalfHeight());
	}

	vector_t vFinalDelta = bBlocked
		? XMVectorSetY(XMVectorZero(), XMVectorGetY(vWorldDelta))
		: vWorldDelta;

	m_pTransformCom->Set_State(STATE::POSITION, vCurPos + vFinalDelta);
}

void CHollow::Update_Collider()
{
	matrix_t matWorld = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr());

	matrix_t matWeaponBone = m_pModelCom->Get_BoneMatrix("sword");
	m_pAttackColliderCom->Update(matWeaponBone * matWorld);

	m_pBodyColliderCom->Update(matWorld);
}

void CHollow::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

	if (m_pHPGauge)
		m_pHPGauge->Late_Update(fTimeDelta);

#ifdef _DEBUG
	//if (m_bAttackColliderActive)
	CGameInstance::Get().Add_DebugComponent(m_pAttackColliderCom);
	CGameInstance::Get().Add_DebugComponent(m_pBodyColliderCom);
#endif // _DEBUG
}

HRESULT CHollow::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (!(m_iMeshMask & (1u << i)))
			continue;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_NormalTexture", i, TEXTURE::NORMAL, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_SpecularTexture", i, TEXTURE::SPECULAR, 0)))
			m_pShaderCom->Bind_Texture("g_SpecularTexture", nullptr);

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CHollow::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Hollow"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Body_Collider_OBB */
	CBounding_OBB::BOUNDING_OBB_DESC OBBDesc{};
	OBBDesc.vSize = float3_t(0.6f, 1.5f, 0.6f);
	OBBDesc.vCenter = float3_t(0.f, OBBDesc.vSize.y * 0.5f, 0.f);
	OBBDesc.vDegree = float3_t(0.f, 0.f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_OBB"),
		TEXT("Com_Body_Collider_OBB"), m_pBodyColliderCom, &OBBDesc)))
		return E_FAIL;

	/* For. Com_Attack_Collider_Sphere */
	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc{};
	SphereDesc.vCenter = float3_t(0.f, 0.f, 0.f);
	SphereDesc.fRadius = 0.45f;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Attack_Collider_Sphere"), m_pAttackColliderCom, &SphereDesc)))
		return E_FAIL;

	if (FAILED(Ready_HPGauge()))
		return E_FAIL;

	return S_OK;
}

HRESULT CHollow::Ready_HPGauge()
{
	CHUD_Monster_Gauge::HUD_MONSTER_GAUGE_DESC GaugeDesc{};
	GaugeDesc.fSizeX = 200.f;
	GaugeDesc.fSizeY = 20.f;
	GaugeDesc.fX = 0.f;
	GaugeDesc.fY = -60.f;
	GaugeDesc.vUVOffset = { 0.5172f, 0.5688f };
	GaugeDesc.vUVScale  = { 0.1063f, 0.0156f };
	GaugeDesc.vFillUVOffset = { 0.5172f, 0.5375f };
	GaugeDesc.vFillUVScale  = { 0.1031f, 0.0156f };
	GaugeDesc.fFillX = 0.f;
	GaugeDesc.fFillY = -60.f;
	GaugeDesc.fFillSizeX = 200.f;
	GaugeDesc.fFillSizeY = 20.f;

	FILE* fp = nullptr;
	fopen_s(&fp, "../Bin/Data/HUD_MonsterGauge_Placements.dat", "rb");
	if (fp)
	{
		fread(&GaugeDesc, sizeof(CHUD_Monster_Gauge::HUD_MONSTER_GAUGE_DESC), 1, fp);
		fclose(fp);
	}

	m_pHPGauge = dynamic_pointer_cast<CHUD_Monster_Gauge>(
		CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Monster_Gauge"), &GaugeDesc));

	if (!m_pHPGauge)
		return E_FAIL;

	return S_OK;
}

HRESULT CHollow::Ready_Arrows()
{
	for (uint32_t i = 0; i < iArrowPoolSize; ++i)
	{
		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Arrow"),
			ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Arrow"), nullptr, &pObj)))
			return E_FAIL;

		auto pArrow = dynamic_pointer_cast<CArrow>(pObj);
		if (!pArrow)
			return E_FAIL;

		m_pArrows.push_back(pArrow);
	}

	return S_OK;
}

HRESULT CHollow::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CHollow> CHollow::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto	pInstance = unique_ptr<CHollow>(new CHollow(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created : CHollow");

	return move(pInstance);
}

shared_ptr<CPrototype> CHollow::Clone(void* pArg)
{
	auto	pInstance = shared_ptr<CHollow>(new CHollow(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CHollow");

	return pInstance;
}
