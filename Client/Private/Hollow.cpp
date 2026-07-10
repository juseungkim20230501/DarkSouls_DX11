#include "Hollow.h"
#include "GameInstance.h"

CHollow::CHollow(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject{ pDevice, pContext }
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

		if (pDesc->eVariant == VARIANT::KNIFE)
			m_iMeshMask = 0b00111; // 0,1,2   (body + knife)
		else if (pDesc->eVariant == VARIANT::CLUB)
			m_iMeshMask = 0b01011; // 0,1,3   (body + club)
		else if (pDesc->eVariant == VARIANT::BOW)
			m_iMeshMask = 0b10011; // 0,1,4   (body + bow)

		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	m_pModelCom->Set_RootMotionBone("c2500 Armature <Hollow>");
	m_pModelCom->Set_Animation(0, true);

	return S_OK;
}

void CHollow::Priority_Update(f32_t fTimeDelta)
{
}

void CHollow::Update(f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	if (true == m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta))
		int a = 10;

	vector_t vWorldRootMotionDelta = XMVector3TransformNormal(vRootMotionDelta, XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	m_pTransformCom->Set_State(STATE::POSITION, vPos + vWorldRootMotionDelta);
}

void CHollow::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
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
