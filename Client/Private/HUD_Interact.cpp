#include "HUD_Interact.h"

#include "GameInstance.h"
#include "Text.h"

CHUD_Interact::CHUD_Interact(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject{ pDevice, pContext }
{
}

CHUD_Interact::~CHUD_Interact()
{
}

HRESULT CHUD_Interact::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHUD_Interact::Initialize(void* pArg)
{
	auto pDesc = static_cast<HUD_INTERACT_DESC*>(pArg);

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_fAlpha = 0.7f;
	m_bVisible = false;

	return S_OK;
}

void CHUD_Interact::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Interact::Update(f32_t fTimeDelta)
{
	if (m_pTextCom)
		m_pTextCom->Update(fTimeDelta);
}

void CHUD_Interact::Late_Update(f32_t fTimeDelta)
{
	if (m_bVisible)
		CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));

	if (m_pTextCom)
		m_pTextCom->Late_Update(fTimeDelta);
}

HRESULT CHUD_Interact::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

void CHUD_Interact::Set_Text(const wstring_t& strText)
{
	if (m_pTextCom)
		m_pTextCom->Set_Text(strText);

	m_bVisible = !strText.empty();
}

void CHUD_Interact::Set_Rect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	__super::Set_Rect(fX, fY, fSizeX, fSizeY);

	if (m_pTextCom)
		m_pTextCom->Set_Position(fX, fY);
}

HRESULT CHUD_Interact::Ready_Components()
{
	/* For.Com_Texture_Frame */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu03"), TEXT("Com_Texture_Frame"), m_pTextureCom_Frame)))
		return E_FAIL;

	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;

	CText::TEXT_DESC TextDesc{};
	TextDesc.fX = m_fX;
	TextDesc.fY = m_fY;
	TextDesc.fScale = 0.6f;
	TextDesc.bCentered = true;

	m_pTextCom = dynamic_pointer_cast<CText>(CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"), &TextDesc));

	if (!m_pTextCom)
		return E_FAIL;

	return S_OK;
}

HRESULT CHUD_Interact::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	if (FAILED(m_pTextureCom_Frame->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(f32_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVOffset", &m_vUVOffset, sizeof(float2_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVScale", &m_vUVScale, sizeof(float2_t))))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CHUD_Interact> CHUD_Interact::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CHUD_Interact>(new CHUD_Interact(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CHUD_Interact");

	return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Interact::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CHUD_Interact>(new CHUD_Interact(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CHUD_Interact");

	return pInstance;
}
