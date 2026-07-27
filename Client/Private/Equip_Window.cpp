#include "Equip_Window.h"

#include "GameInstance.h"
#include "Text.h"
#include "HUD_Slot_Icon.h"
#include "Item.h"

namespace
{
	constexpr float2_t g_vIconUVOffset  = { 0.0000f, 0.0000f };
	constexpr float2_t g_vIconUVScale   = { 0.1562f, 0.3187f };

	constexpr float2_t g_vWeaponTypeIconUVOffset = { 0.0000f, 0.3562f };
	constexpr float2_t g_vWeaponTypeIconUVScale  = { 0.0766f, 0.2875f };

	constexpr float2_t g_vShieldTypeIconUVOffset = { 0.0812f, 0.3438f };
	constexpr float2_t g_vShieldTypeIconUVScale  = { 0.0703f, 0.2875f };

	constexpr float2_t g_vArmorTypeIconUVOffset = { 0.2328f, 0.3562f };
	constexpr float2_t g_vArmorTypeIconUVScale  = { 0.0703f, 0.2937f };

	constexpr float2_t g_vSlotIconUVOffset = { 0.4594f, 0.5000f };
	constexpr float2_t g_vSlotIconUVScale  = { 0.0984f, 0.2281f };
}

CEquip_Window::CEquip_Window(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject { pDevice, pContext }
{
}

CEquip_Window::~CEquip_Window()
{
}

HRESULT CEquip_Window::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CEquip_Window::Initialize(void* pArg)
{
	auto pDesc = static_cast<EQUIP_WINDOW_DESC*>(pArg);

	m_fIconX = pDesc->fIconX;
	m_fIconY = pDesc->fIconY;
	m_fIconSizeX = pDesc->fIconSizeX;
	m_fIconSizeY = pDesc->fIconSizeY;

	m_fWeaponTypeIconX = pDesc->fWeaponTypeIconX;
	m_fWeaponTypeIconY = pDesc->fWeaponTypeIconY;
	m_fWeaponTypeIconSizeX = pDesc->fWeaponTypeIconSizeX;
	m_fWeaponTypeIconSizeY = pDesc->fWeaponTypeIconSizeY;

	m_fShieldTypeIconX = pDesc->fShieldTypeIconX;
	m_fShieldTypeIconY = pDesc->fShieldTypeIconY;
	m_fShieldTypeIconSizeX = pDesc->fShieldTypeIconSizeX;
	m_fShieldTypeIconSizeY = pDesc->fShieldTypeIconSizeY;

	m_fArmorTypeIconX = pDesc->fArmorTypeIconX;
	m_fArmorTypeIconY = pDesc->fArmorTypeIconY;
	m_fArmorTypeIconSizeX = pDesc->fArmorTypeIconSizeX;
	m_fArmorTypeIconSizeY = pDesc->fArmorTypeIconSizeY;

	for (uint32_t i = 0; i < SLOT_ICON_COUNT; ++i)
	{
		m_fSlotIconX[i] = pDesc->fSlotIconX[i];
		m_fSlotIconY[i] = pDesc->fSlotIconY[i];
		m_fSlotIconSizeX[i] = pDesc->fSlotIconSizeX[i];
		m_fSlotIconSizeY[i] = pDesc->fSlotIconSizeY[i];
	}

	for (uint32_t i = 0; i < SELECTION_SLOT_COUNT; ++i)
	{
		m_fSelectionSlotX[i] = pDesc->fSelectionSlotX[i];
		m_fSelectionSlotY[i] = pDesc->fSelectionSlotY[i];
		m_fSelectionSlotSizeX[i] = pDesc->fSelectionSlotSizeX[i];
		m_fSelectionSlotSizeY[i] = pDesc->fSelectionSlotSizeY[i];
	}

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_fAlpha = 1.f;

	return S_OK;
}

void CEquip_Window::Priority_Update(f32_t fTimeDelta)
{
}

void CEquip_Window::Update(f32_t fTimeDelta)
{
}

void CEquip_Window::Late_Update(f32_t fTimeDelta)
{
	if (!m_bVisible)
		return;

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CEquip_Window::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	float4x4_t IconWorldMatrix = Compute_WorldMatrix(m_fIconX, m_fIconY, m_fIconSizeX, m_fIconSizeY);
	if (FAILED(Bind_ShaderResources_Sub(m_pTextureCom_Icon, IconWorldMatrix, g_vIconUVOffset, g_vIconUVScale)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	float4x4_t WeaponTypeIconWorldMatrix = Compute_WorldMatrix(m_fWeaponTypeIconX, m_fWeaponTypeIconY, m_fWeaponTypeIconSizeX, m_fWeaponTypeIconSizeY);
	if (FAILED(Bind_ShaderResources_Sub(m_pTextureCom_TypeIcon, WeaponTypeIconWorldMatrix, g_vWeaponTypeIconUVOffset, g_vWeaponTypeIconUVScale)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	float4x4_t ShieldTypeIconWorldMatrix = Compute_WorldMatrix(m_fShieldTypeIconX, m_fShieldTypeIconY, m_fShieldTypeIconSizeX, m_fShieldTypeIconSizeY);
	if (FAILED(Bind_ShaderResources_Sub(m_pTextureCom_TypeIcon, ShieldTypeIconWorldMatrix, g_vShieldTypeIconUVOffset, g_vShieldTypeIconUVScale)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	float4x4_t ArmorTypeIconWorldMatrix = Compute_WorldMatrix(m_fArmorTypeIconX, m_fArmorTypeIconY, m_fArmorTypeIconSizeX, m_fArmorTypeIconSizeY);
	if (FAILED(Bind_ShaderResources_Sub(m_pTextureCom_TypeIcon, ArmorTypeIconWorldMatrix, g_vArmorTypeIconUVOffset, g_vArmorTypeIconUVScale)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	for (uint32_t i = 0; i < SLOT_ICON_COUNT; ++i)
	{
		float4x4_t SlotIconWorldMatrix = Compute_WorldMatrix(m_fSlotIconX[i], m_fSlotIconY[i], m_fSlotIconSizeX[i], m_fSlotIconSizeY[i]);
		if (FAILED(Bind_ShaderResources_Sub(m_pTextureCom_SlotIcon, SlotIconWorldMatrix, g_vSlotIconUVOffset, g_vSlotIconUVScale)))
			return E_FAIL;

		if (FAILED(m_pVIBufferCom->Bind_Resources()))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(2)))
			return E_FAIL;

		if (FAILED(m_pVIBufferCom->Render()))
			return E_FAIL;
	}

	for (uint32_t i = 0; i < SELECTION_SLOT_COUNT; ++i)
	{
		if (!m_bSelectionSlotVisible[i])
			continue;

		float4x4_t SelectionSlotWorldMatrix = Compute_WorldMatrix(m_fSelectionSlotX[i], m_fSelectionSlotY[i], m_fSelectionSlotSizeX[i], m_fSelectionSlotSizeY[i]);
		if (FAILED(Bind_ShaderResources_Sub(m_pTextureCom_SlotIcon, SelectionSlotWorldMatrix, g_vSlotIconUVOffset, g_vSlotIconUVScale)))
			return E_FAIL;

		if (FAILED(m_pVIBufferCom->Bind_Resources()))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(2)))
			return E_FAIL;

		if (FAILED(m_pVIBufferCom->Render()))
			return E_FAIL;
	}

	return S_OK;
}

void CEquip_Window::Set_IconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	m_fIconX = fX;
	m_fIconY = fY;
	m_fIconSizeX = fSizeX;
	m_fIconSizeY = fSizeY;
}

void CEquip_Window::Set_WeaponTypeIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	m_fWeaponTypeIconX = fX;
	m_fWeaponTypeIconY = fY;
	m_fWeaponTypeIconSizeX = fSizeX;
	m_fWeaponTypeIconSizeY = fSizeY;
}

void CEquip_Window::Set_ShieldTypeIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	m_fShieldTypeIconX = fX;
	m_fShieldTypeIconY = fY;
	m_fShieldTypeIconSizeX = fSizeX;
	m_fShieldTypeIconSizeY = fSizeY;
}

void CEquip_Window::Set_ArmorTypeIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	m_fArmorTypeIconX = fX;
	m_fArmorTypeIconY = fY;
	m_fArmorTypeIconSizeX = fSizeX;
	m_fArmorTypeIconSizeY = fSizeY;
}

void CEquip_Window::Set_SlotIconRect(uint32_t iIndex, f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	if (iIndex >= SLOT_ICON_COUNT)
		return;

	m_fSlotIconX[iIndex] = fX;
	m_fSlotIconY[iIndex] = fY;
	m_fSlotIconSizeX[iIndex] = fSizeX;
	m_fSlotIconSizeY[iIndex] = fSizeY;
}

void CEquip_Window::Set_SelectionSlotRect(uint32_t iIndex, f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	if (iIndex >= SELECTION_SLOT_COUNT)
		return;

	m_fSelectionSlotX[iIndex] = fX;
	m_fSelectionSlotY[iIndex] = fY;
	m_fSelectionSlotSizeX[iIndex] = fSizeX;
	m_fSelectionSlotSizeY[iIndex] = fSizeY;
}

void CEquip_Window::Set_Visible(bool_t bVisible)
{
	m_bVisible = bVisible;

	if (m_pTitleText)
		m_pTitleText->Set_Visible(m_bVisible);

	if (m_pTooltipText)
		m_pTooltipText->Set_Visible(m_bVisible);

	for (uint32_t i = 0; i < SLOT_ICON_COUNT; ++i)
	{
		if (m_pSlotItemIcons[i])
			m_pSlotItemIcons[i]->Set_Visible(m_bVisible);
	}

	if (!m_bVisible)
		Hide_Selection();
}

void CEquip_Window::Set_TitleText(shared_ptr<CText> pTitleText)
{
	m_pTitleText = pTitleText;

	if (m_pTitleText)
		m_pTitleText->Set_Visible(m_bVisible);
}

void CEquip_Window::Set_TooltipText(shared_ptr<CText> pTooltipText)
{
	m_pTooltipText = pTooltipText;

	if (m_pTooltipText)
		m_pTooltipText->Set_Visible(m_bVisible);
}

void CEquip_Window::Set_SlotItemIcon(uint32_t iIndex, shared_ptr<CHUD_Slot_Icon> pIcon)
{
	if (iIndex >= SLOT_ICON_COUNT)
		return;

	m_pSlotItemIcons[iIndex] = pIcon;

	if (m_pSlotItemIcons[iIndex])
		m_pSlotItemIcons[iIndex]->Set_Visible(m_bVisible);
}

void CEquip_Window::Set_SelectionSlotIcon(uint32_t iIndex, shared_ptr<CHUD_Slot_Icon> pIcon)
{
	if (iIndex >= SELECTION_SLOT_COUNT)
		return;

	m_pSelectionIcons[iIndex] = pIcon;

	if (m_pSelectionIcons[iIndex])
		m_pSelectionIcons[iIndex]->Set_Visible(false);
}

void CEquip_Window::Set_SelectionSlotText(uint32_t iIndex, shared_ptr<CText> pText)
{
	if (iIndex >= SELECTION_SLOT_COUNT)
		return;

	m_pSelectionTexts[iIndex] = pText;

	if (m_pSelectionTexts[iIndex])
		m_pSelectionTexts[iIndex]->Set_Visible(false);
}

void CEquip_Window::Show_Selection(const vector<ITEM_ID>& items, function<void(ITEM_ID)> OnSelect)
{
	for (uint32_t i = 0; i < SELECTION_SLOT_COUNT; ++i)
	{
		if (i < items.size())
		{
			ITEM_ID eItemID = items[i];

			if (m_pSelectionIcons[i])
			{
				m_pSelectionIcons[i]->Set_Item(eItemID);
				m_pSelectionIcons[i]->Set_OnClick([this, eItemID, OnSelect]()
				{
					CGameInstance::Get().Play_Sound(TEXT("SE_cursol_CURSOL_OK"));

					if (OnSelect)
						OnSelect(eItemID);

					Hide_Selection();
				});
				m_pSelectionIcons[i]->Set_Visible(true);
			}

			if (m_pSelectionTexts[i])
			{
				m_pSelectionTexts[i]->Set_Text(CItem::Get_ItemName(eItemID));
				m_pSelectionTexts[i]->Set_Visible(true);
			}

			m_bSelectionSlotVisible[i] = true;
		}
		else
		{
			if (m_pSelectionIcons[i])
				m_pSelectionIcons[i]->Set_Visible(false);

			if (m_pSelectionTexts[i])
				m_pSelectionTexts[i]->Set_Visible(false);

			m_bSelectionSlotVisible[i] = false;
		}
	}
}

void CEquip_Window::Hide_Selection()
{
	for (uint32_t i = 0; i < SELECTION_SLOT_COUNT; ++i)
	{
		if (m_pSelectionIcons[i])
			m_pSelectionIcons[i]->Set_Visible(false);

		if (m_pSelectionTexts[i])
			m_pSelectionTexts[i]->Set_Visible(false);

		m_bSelectionSlotVisible[i] = false;
	}
}

HRESULT CEquip_Window::Ready_Components()
{
	/* For.Com_Texture_Frame */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu03"), TEXT("Com_Texture_Frame"), m_pTextureCom_Frame)))
		return E_FAIL;

	/* For.Com_Texture_Icon */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu11"), TEXT("Com_Texture_Icon"), m_pTextureCom_Icon)))
		return E_FAIL;

	/* For.Com_Texture_TypeIcon */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu12"), TEXT("Com_Texture_TypeIcon"), m_pTextureCom_TypeIcon)))
		return E_FAIL;

	/* For.Com_Texture_SlotIcon */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu07_1"), TEXT("Com_Texture_SlotIcon"), m_pTextureCom_SlotIcon)))
		return E_FAIL;

	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CEquip_Window::Bind_ShaderResources()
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

HRESULT CEquip_Window::Bind_ShaderResources_Sub(shared_ptr<CTexture> pTextureCom, const float4x4_t& WorldMatrix, const float2_t& vUVOffset, const float2_t& vUVScale)
{
	if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &WorldMatrix)))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	if (FAILED(pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(f32_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVOffset", &vUVOffset, sizeof(float2_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVScale", &vUVScale, sizeof(float2_t))))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CEquip_Window> CEquip_Window::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CEquip_Window>(new CEquip_Window(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CEquip_Window");

	return move(pInstance);
}

shared_ptr<CPrototype> CEquip_Window::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CEquip_Window>(new CEquip_Window(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CEquip_Window");

	return pInstance;
}
