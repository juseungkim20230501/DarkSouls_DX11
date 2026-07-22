#include "HUD_Gain.h"

#include "GameInstance.h"
#include "Text.h"
#include "HUD_Slot_Icon.h"
#include "Item.h"

namespace
{
	constexpr f32_t g_fShowDuration = 2.5f;
}

CHUD_Gain::CHUD_Gain(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject{ pDevice, pContext }
{
}

CHUD_Gain::~CHUD_Gain()
{
}

HRESULT CHUD_Gain::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHUD_Gain::Initialize(void* pArg)
{
	auto pDesc = static_cast<HUD_GAIN_DESC*>(pArg);

	m_fIconX = pDesc->fIconX;
	m_fIconY = pDesc->fIconY;
	m_fIconSize = pDesc->fIconSize;
	m_fNameX = pDesc->fNameX;
	m_fNameY = pDesc->fNameY;
	m_fCountX = pDesc->fCountX;
	m_fCountY = pDesc->fCountY;

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_fAlpha = 1.f;
	m_bVisible = false;

	return S_OK;
}

void CHUD_Gain::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Gain::Update(f32_t fTimeDelta)
{
	if (m_pIconCom)
		m_pIconCom->Update(fTimeDelta);

	if (m_pNameTextCom)
		m_pNameTextCom->Update(fTimeDelta);

	if (m_pCountTextCom)
		m_pCountTextCom->Update(fTimeDelta);

	if (!m_bVisible)
		return;

	m_fShowTimer -= fTimeDelta;

	if (m_fShowTimer <= 0.f)
		m_bVisible = false;
}

void CHUD_Gain::Late_Update(f32_t fTimeDelta)
{
	if (!m_bVisible)
		return;

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));

	if (m_pIconCom)
		m_pIconCom->Late_Update(fTimeDelta);

	if (m_pNameTextCom)
		m_pNameTextCom->Late_Update(fTimeDelta);

	if (m_pCountTextCom)
		m_pCountTextCom->Late_Update(fTimeDelta);
}

HRESULT CHUD_Gain::Render()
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

void CHUD_Gain::Show(ITEM_ID eItemID, int32_t iCount)
{
	if (m_pIconCom)
		m_pIconCom->Set_Item(eItemID);

	if (m_pNameTextCom)
		m_pNameTextCom->Set_Text(CItem::Get_ItemName(eItemID));

	if (m_pCountTextCom)
		m_pCountTextCom->Set_Text(iCount > 1 ? (wstring_t(TEXT("x")) + to_wstring(iCount)) : TEXT(""));

	m_bVisible = true;
	m_fShowTimer = g_fShowDuration;
}

void CHUD_Gain::Set_IconRect(f32_t fX, f32_t fY, f32_t fSize)
{
	if (m_pIconCom)
		m_pIconCom->Set_Rect(fX, fY, fSize, fSize);
}

void CHUD_Gain::Set_NamePosition(f32_t fX, f32_t fY)
{
	if (m_pNameTextCom)
		m_pNameTextCom->Set_Position(fX, fY);
}

void CHUD_Gain::Set_CountPosition(f32_t fX, f32_t fY)
{
	if (m_pCountTextCom)
		m_pCountTextCom->Set_Position(fX, fY);
}

HRESULT CHUD_Gain::Ready_Components()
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

	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC IconDesc{};
	IconDesc.fX = m_fIconX;
	IconDesc.fY = m_fIconY;
	IconDesc.fSizeX = m_fIconSize;
	IconDesc.fSizeY = m_fIconSize;

	m_pIconCom = dynamic_pointer_cast<CHUD_Slot_Icon>(CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"), &IconDesc));

	if (!m_pIconCom)
		return E_FAIL;

	CText::TEXT_DESC NameDesc{};
	NameDesc.fX = m_fNameX;
	NameDesc.fY = m_fNameY;
	NameDesc.fScale = 0.55f;

	m_pNameTextCom = dynamic_pointer_cast<CText>(CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"), &NameDesc));

	if (!m_pNameTextCom)
		return E_FAIL;

	CText::TEXT_DESC CountDesc{};
	CountDesc.fX = m_fCountX;
	CountDesc.fY = m_fCountY;
	CountDesc.fScale = 0.5f;

	m_pCountTextCom = dynamic_pointer_cast<CText>(CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"), &CountDesc));

	if (!m_pCountTextCom)
		return E_FAIL;

	return S_OK;
}

HRESULT CHUD_Gain::Bind_ShaderResources()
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

unique_ptr<CHUD_Gain> CHUD_Gain::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CHUD_Gain>(new CHUD_Gain(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CHUD_Gain");

	return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Gain::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CHUD_Gain>(new CHUD_Gain(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CHUD_Gain");

	return pInstance;
}
