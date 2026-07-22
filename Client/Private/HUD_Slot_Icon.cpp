#include "HUD_Slot_Icon.h"

#include "GameInstance.h"
#include "Text.h"

CHUD_Slot_Icon::CHUD_Slot_Icon(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject{ pDevice, pContext }
{
}

CHUD_Slot_Icon::~CHUD_Slot_Icon()
{
}

HRESULT CHUD_Slot_Icon::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHUD_Slot_Icon::Initialize(void* pArg)
{
	auto pDesc = static_cast<HUD_SLOT_ICON_DESC*>(pArg);

	m_OnClick = pDesc->OnClick;

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_fAlpha = 1.f;

	return S_OK;
}

void CHUD_Slot_Icon::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Slot_Icon::Update(f32_t fTimeDelta)
{
	if (m_pLabelText)
		m_pLabelText->Update(fTimeDelta);

	if (!m_bVisible || !m_OnClick)
		return;

	::POINT ptMouse{};
	GetCursorPos(&ptMouse);
	ScreenToClient(g_hWnd, &ptMouse);

	bool_t isHover = ptMouse.x >= m_fX - m_fSizeX * 0.5f && ptMouse.x <= m_fX + m_fSizeX * 0.5f &&
		ptMouse.y >= m_fY - m_fSizeY * 0.5f && ptMouse.y <= m_fY + m_fSizeY * 0.5f;

	bool_t isClickDown = 0 != (CGameInstance::Get().Get_DIMouseState(DIM::LB) & 0x80);

	if (isHover && isClickDown && !m_bPrevClickDown)
		m_OnClick();

	m_bPrevClickDown = isClickDown;
}

void CHUD_Slot_Icon::Late_Update(f32_t fTimeDelta)
{
	if (!m_bVisible)
		return;

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));

	if (m_pLabelText && ITEM_ID::END != m_eItemID)
		m_pLabelText->Late_Update(fTimeDelta);
}

HRESULT CHUD_Slot_Icon::Render()
{
	if (ITEM_ID::END == m_eItemID)
		return S_OK;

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

void CHUD_Slot_Icon::Set_Item(ITEM_ID eItemID)
{
	m_eItemID = eItemID;

	constexpr f32_t fCellSizeU = 164.f / 2048.f;
	constexpr f32_t fCellSizeV = 184.f / 2048.f;

	m_vUVScale = float2_t(fCellSizeU, fCellSizeV);

	switch (eItemID)
	{
	case ITEM_ID::STRAIGHT_SWORD_HILT:
		m_eIconAtlas = ICON_ATLAS::ICON00;
		m_vUVOffset = float2_t(9.f * fCellSizeU, 0.f * fCellSizeV);
		break;

	case ITEM_ID::DRAKE_SWORD:
		m_eIconAtlas = ICON_ATLAS::ICON00;
		m_vUVOffset = float2_t(5.f * fCellSizeU, 1.f * fCellSizeV);
		break;

	case ITEM_ID::SPIDER_SHIELD:
		m_eIconAtlas = ICON_ATLAS::ICON00;
		m_vUVOffset = float2_t(7.f * fCellSizeU, 10.f * fCellSizeV);
		break;

	case ITEM_ID::ESTUS_FLASK:
		m_eIconAtlas = ICON_ATLAS::ICON20;
		m_vUVOffset = float2_t(5.f * fCellSizeU, 0.f * fCellSizeV);
		break;

	case ITEM_ID::KEY_START_AREA:
	case ITEM_ID::KEY_BASEMENT:
	case ITEM_ID::KEY_SECOND_FLOOR:
		m_eIconAtlas = ICON_ATLAS::ICON20;
		m_vUVOffset = float2_t(1.f * fCellSizeU, 5.f * fCellSizeV);
		break;

	case ITEM_ID::ELITE_KNIGHT_HEAD:
		m_eIconAtlas = ICON_ATLAS::ICON11;
		m_vUVOffset = float2_t(5.f * fCellSizeU, 4.f * fCellSizeV);
		break;

	case ITEM_ID::ELITE_KNIGHT_BODY:
		m_eIconAtlas = ICON_ATLAS::ICON11;
		m_vUVOffset = float2_t(6.f * fCellSizeU, 4.f * fCellSizeV);
		break;

	case ITEM_ID::ELITE_KNIGHT_ARM:
		m_eIconAtlas = ICON_ATLAS::ICON11;
		m_vUVOffset = float2_t(7.f * fCellSizeU, 4.f * fCellSizeV);
		break;

	case ITEM_ID::ELITE_KNIGHT_LEG:
		m_eIconAtlas = ICON_ATLAS::ICON11;
		m_vUVOffset = float2_t(8.f * fCellSizeU, 4.f * fCellSizeV);
		break;

	default:
		break;
	}
}

void CHUD_Slot_Icon::Set_Label(const wchar_t* pName, int32_t iCount)
{
	if (!m_pLabelText)
	{
		CText::TEXT_DESC TextDesc{};
		TextDesc.fX = m_fX;
		TextDesc.fY = m_fY + m_fSizeY * 0.5f + 12.f;
		TextDesc.fScale = 0.5f;
		TextDesc.bCentered = true;

		m_pLabelText = dynamic_pointer_cast<CText>(CGameInstance::Get().Clone_Prototype(
			ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"), &TextDesc));

		if (!m_pLabelText)
			return;
	}

	wstring_t strLabel = pName ? pName : TEXT("");

	if (iCount > 0)
		strLabel += TEXT(" ") + to_wstring(iCount);

	m_pLabelText->Set_Text(strLabel);
}

HRESULT CHUD_Slot_Icon::Ready_Components()
{
	/* For.Com_Texture_Icon00 */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon00"), TEXT("Com_Texture_Icon00"), m_pTextureCom_Icon00)))
		return E_FAIL;

	/* For.Com_Texture_Icon20 */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon20"), TEXT("Com_Texture_Icon20"), m_pTextureCom_Icon20)))
		return E_FAIL;

	/* For.Com_Texture_Icon11 */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon11"), TEXT("Com_Texture_Icon11"), m_pTextureCom_Icon11)))
		return E_FAIL;

	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CHUD_Slot_Icon::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	shared_ptr<CTexture> pTextureCom = m_pTextureCom_Icon00;
	if (ICON_ATLAS::ICON20 == m_eIconAtlas)
		pTextureCom = m_pTextureCom_Icon20;
	else if (ICON_ATLAS::ICON11 == m_eIconAtlas)
		pTextureCom = m_pTextureCom_Icon11;

	if (FAILED(pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(f32_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVOffset", &m_vUVOffset, sizeof(float2_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVScale", &m_vUVScale, sizeof(float2_t))))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CHUD_Slot_Icon> CHUD_Slot_Icon::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CHUD_Slot_Icon>(new CHUD_Slot_Icon(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CHUD_Slot_Icon");

	return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Slot_Icon::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CHUD_Slot_Icon>(new CHUD_Slot_Icon(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CHUD_Slot_Icon");

	return pInstance;
}
