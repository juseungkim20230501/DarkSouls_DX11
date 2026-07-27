#include "Bonfire.h"

#include "GameInstance.h"
#include "Player.h"
#include "Torch.h"

CBonfire::CBonfire(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject{ pDevice, pContext }
{
}

CBonfire::~CBonfire()
{
}

HRESULT CBonfire::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBonfire::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (pArg)
	{
		auto pDesc = static_cast<BONFIRE_DESC*>(pArg);
		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	return S_OK;
}

void CBonfire::Priority_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
}

void CBonfire::Update(f32_t fTimeDelta)
{
	m_pColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));

	/* Lazily spawn the flame once ignited (covers both Interact and future load-as-lit). */
	if (m_isIgnited && !m_pFlame)
		Ready_Flame();

	if (m_pFlame)
		m_pFlame->Update(fTimeDelta);
}

void CBonfire::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

	if (m_pFlame)
		m_pFlame->Late_Update(fTimeDelta);

#ifdef _DEBUG
	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);
#endif // _DEBUG

}

HRESULT CBonfire::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; ++i)
	{
		m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0);
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_NormalTexture", i, TEXTURE::NORMAL, 0)))
			m_pShaderCom->Bind_Texture("g_NormalTexture", nullptr);
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_SpecularTexture", i, TEXTURE::SPECULAR, 0)))
			m_pShaderCom->Bind_Texture("g_SpecularTexture", nullptr);

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CBonfire::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o0200"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Collider_AABB */
	CBounding_AABB::BOUNDING_AABB_DESC AABBDesc{};
	AABBDesc.vSize = float3_t(0.8f, 1.2f, 0.8f);
	AABBDesc.vCenter = float3_t(0.f, AABBDesc.vSize.y * 0.5f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider_AABB"), m_pColliderCom, &AABBDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBonfire::Ready_Flame()
{
	CTorch::TORCH_DESC Desc{};
	Desc.fScale = 1.f;
	Desc.vColor = float4_t(1.f, 1.f, 1.f, 1.f);

	/* Place the flame a bit above the bonfire logs. */
	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.5f, 0.f, 0.f);
	XMStoreFloat3(&Desc.vPosition, vPos);

	m_pFlame = dynamic_pointer_cast<CTorch>(CGameInstance::Get().Clone_Prototype(
		ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Torch"), &Desc));
	if (!m_pFlame)
		return E_FAIL;

	CGameInstance::Get().Play_Sound_3D(TEXT("SE_torch"), Desc.vPosition, 0.6f, 2.f, 10.f);

	return S_OK;
}

HRESULT CBonfire::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

void CBonfire::Interact(CPlayer& player)
{
	player.Enter_Bonfire(static_pointer_cast<CBonfire>(shared_from_this()));
}

unique_ptr<CBonfire> CBonfire::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CBonfire>(new CBonfire(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CBonfire");

	return move(pInstance);
}

shared_ptr<CPrototype> CBonfire::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CPrototype>(new CBonfire(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CBonfire");

	return pInstance;
}