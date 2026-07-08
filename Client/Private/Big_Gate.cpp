#include "Big_Gate.h"

#include "GameInstance.h"
#include "Player.h"

CBig_Gate::CBig_Gate(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject{ pDevice, pContext }
{
}

CBig_Gate::~CBig_Gate()
{
}

#ifdef _DEBUG
uint32_t CBig_Gate::Get_NumAnimations() const
{
	return m_pModelCom->Get_NumAnimations();
}

uint32_t CBig_Gate::Get_CurrentAnimIndex() const
{
	return m_pModelCom->Get_CurrentAnimIndex();
}

const char_t* CBig_Gate::Get_AnimationName(uint32_t iAnimIndex) const
{
	return m_pModelCom->Get_AnimationName(iAnimIndex);
}

void CBig_Gate::Set_AnimationIndex(uint32_t iAnimIndex)
{
	m_pModelCom->Set_Animation(iAnimIndex, true);
	m_isOpening = true;
}
#endif // _DEBUG

HRESULT CBig_Gate::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBig_Gate::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_pModelCom->Set_RootMotionBone("o8541 Armature");

	if (pArg)
	{
		const BIGGATE_DESC* pDesc = static_cast<const BIGGATE_DESC*>(pArg);

		Apply_Transform(*pDesc);
	}

	m_pModelCom->Play_Animation(0.f);

	return S_OK;
}

void CBig_Gate::Open()
{
	if (m_isOpening)
		return;

	m_isOpening = true;
	m_pModelCom->Set_Animation(1, false);
}

void CBig_Gate::Apply_Transform(const BIGGATE_DESC& desc)
{
	m_pTransformCom->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CBig_Gate::Priority_Update(f32_t fTimeDelta)
{
	if (!m_isOpening)
		CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
}

void CBig_Gate::Update(f32_t fTimeDelta)
{
	if (m_isOpening)
		m_pModelCom->Play_Animation(fTimeDelta);

	if (m_pModelCom->Get_CurrentAnimProgress() <= 0.f)
		m_pColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CBig_Gate::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CBig_Gate::Render()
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
	m_pColliderCom->Render();
#endif // _DEBUG

	return S_OK;
}

HRESULT CBig_Gate::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8541"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Collider_AABB */
	CBounding_AABB::BOUNDING_AABB_DESC AABBDesc{};
	AABBDesc.vSize = float3_t(1.5f, 1.8f, 0.2f);
	AABBDesc.vCenter = float3_t(-AABBDesc.vSize.x * 0.5f, AABBDesc.vSize.y * 0.5f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider_AABB"), m_pColliderCom, &AABBDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBig_Gate::Bind_ShaderResources()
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

void CBig_Gate::Interact(CPlayer& player)
{
	player.Enter_Gate(static_pointer_cast<CBig_Gate>(shared_from_this()), CPlayer::PLAYER_STATE::DOOR_OPEN_HEAVY);
}

unique_ptr<CBig_Gate> CBig_Gate::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CBig_Gate>(new CBig_Gate(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CBig_Gate");

	return move(pInstance);
}

shared_ptr<CPrototype> CBig_Gate::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CBig_Gate>(new CBig_Gate(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CBig_Gate");

	return pInstance;
}