#include "Ladder.h"

#include "GameInstance.h"
#include "Player.h"

CLadder::CLadder(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CLadder::~CLadder()
{
}

HRESULT CLadder::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CLadder::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (pArg)
	{
		auto pDesc = static_cast<LADDER_DESC*>(pArg);
		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
		m_fHeight = pDesc->fHeight;
	}

	return S_OK;
}

void CLadder::Priority_Update(f32_t fTimeDelta)
{
}

void CLadder::Update(f32_t fTimeDelta)
{
}

void CLadder::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CLadder::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
			return E_FAIL;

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

HRESULT CLadder::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8500"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLadder::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

void CLadder::Interact(CPlayer& player)
{
	player.Enter_Ladder(static_pointer_cast<CLadder>(shared_from_this()));
}

const wchar_t* CLadder::Get_InteractText(const CPlayer& player) const
{
	f32_t fPlayerY = XMVectorGetY(player.Get_Transform()->Get_State(STATE::POSITION));
	f32_t fDistToTop = fabsf(fPlayerY - XMVectorGetY(Get_TopPosition()));
	f32_t fDistToBottom = fabsf(fPlayerY - XMVectorGetY(Get_BottomPosition()));

	return (fDistToBottom <= fDistToTop) ? TEXT("올라간다") : TEXT("내려간다");
}

unique_ptr<CLadder> CLadder::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CLadder>(new CLadder(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CLadder");

	return move(pInstance);
}

shared_ptr<CPrototype> CLadder::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CLadder>(new CLadder(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CLadder");

	return pInstance;
}