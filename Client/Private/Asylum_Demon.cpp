#include "Asylum_Demon_States.h"
#include "GameInstance.h"
#include "Collision.h"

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

#ifdef _DEBUG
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
#endif // _DEBUG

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
	m_pCurrentState = make_unique<CState_Idle>();
	m_pCurrentState->Enter(*this);

	return S_OK;
}

void CAsylum_Demon::Priority_Update(f32_t fTimeDelta)
{
}

void CAsylum_Demon::Update(f32_t fTimeDelta)
{
	m_pPendingDestroy.reset();

	if (!m_isMeeting && CGameInstance::Get().Get_DIKeyState(DIK_8) & 0x80)
	{
		m_isMeeting = true;
		Change_State(make_unique<CState_Appear>());
	}

	m_fAttackCooldown = max(0.f, m_fAttackCooldown - fTimeDelta);

	if (m_pCurrentState)
		m_pCurrentState->Update(*this, fTimeDelta);

	Update_Collider();
}

void CAsylum_Demon::Change_State(unique_ptr<IBossState> pNewState)
{
	if (m_pCurrentState) m_pCurrentState->Exit(*this);
	m_pPendingDestroy = move(m_pCurrentState);
	m_pCurrentState   = move(pNewState);
	if (m_pCurrentState) m_pCurrentState->Enter(*this);
}

void CAsylum_Demon::Update_Ground()
{
	constexpr f32_t fStepHeight = 0.5f;

	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vGroundCheckOrigin = vPos + XMVectorSet(0.f, fStepHeight, 0.f, 0.f);
	f32_t    fGroundHitDistance = {};

	if (m_pCollisionCom->Raycast(vGroundCheckOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), 2.f * fStepHeight + 0.01f, &fGroundHitDistance))
	{
		vector_t vGroundPos = vGroundCheckOrigin - XMVectorSet(0.f, fGroundHitDistance, 0.f, 0.f);
		m_pTransformCom->Set_State(STATE::POSITION, vGroundPos);
	}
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

void CAsylum_Demon::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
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

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

#ifdef _DEBUG
	m_pAttackColliderCom->Render();
	m_pHeadColliderCom->Render();
	m_pBodyColliderCom->Render();
#endif // _DEBUG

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
	OBBDesc.vSize = float3_t(3.f, 3.f, 3.f);
	OBBDesc.vCenter = float3_t(0.f, OBBDesc.vSize.y * 0.5f, 0.f);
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
	if (FAILED(CGameInstance::Get().Bind_CamPosition(m_pShaderCom, "g_vCamPosition")))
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
