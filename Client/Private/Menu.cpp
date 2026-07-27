#include "Menu.h"

#include "GameInstance.h"
#include "Text.h"
#include "Equip_Window.h"

namespace
{
	constexpr float2_t g_vInvenIconUVOffset_Empty    = { 0.1094f, 0.7875f };
	constexpr float2_t g_vInvenIconUVScale_Empty     = { 0.1063f, 0.2125f };
	constexpr float2_t g_vInvenIconUVOffset_Selected = { 0.1094f, 0.5875f };
	constexpr float2_t g_vInvenIconUVScale_Selected  = { 0.1047f, 0.2000f };

	constexpr float2_t g_vEquipIconUVOffset_Empty    = { 0.0000f, 0.7875f };
	constexpr float2_t g_vEquipIconUVScale_Empty     = { 0.1063f, 0.2094f };
	constexpr float2_t g_vEquipIconUVOffset_Selected = { 0.0000f, 0.5813f };
	constexpr float2_t g_vEquipIconUVScale_Selected  = { 0.1063f, 0.2094f };
}

CMenu::CMenu(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject { pDevice, pContext}
{
}

CMenu::~CMenu()
{
}

HRESULT CMenu::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CMenu::Initialize(void* pArg)
{
	auto pDesc = static_cast<MENU_DESC*>(pArg);

	m_fInvenIconX = pDesc->fInvenIconX;
	m_fInvenIconY = pDesc->fInvenIconY;
	m_fInvenIconSizeX = pDesc->fInvenIconSizeX;
	m_fInvenIconSizeY = pDesc->fInvenIconSizeY;

	m_fEquipIconX = pDesc->fEquipIconX;
	m_fEquipIconY = pDesc->fEquipIconY;
	m_fEquipIconSizeX = pDesc->fEquipIconSizeX;
	m_fEquipIconSizeY = pDesc->fEquipIconSizeY;

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_fAlpha = 1.f;

	return S_OK;
}

void CMenu::Priority_Update(f32_t fTimeDelta)
{
}

void CMenu::Update(f32_t fTimeDelta)
{
	if (!m_bVisible)
		return;

	bool_t bPrevInvenHover = m_bInvenIconHover;
	bool_t bPrevEquipHover = m_bEquipIconHover;

	m_bInvenIconHover = Check_Hover(m_fInvenIconX, m_fInvenIconY, m_fInvenIconSizeX, m_fInvenIconSizeY);
	m_bEquipIconHover = Check_Hover(m_fEquipIconX, m_fEquipIconY, m_fEquipIconSizeX, m_fEquipIconSizeY);

	/* 아이콘에 커서가 새로 올라오는 순간에만 1회 재생 (호버 유지 중엔 재생 안 함) */
	if ((m_bInvenIconHover && !bPrevInvenHover) || (m_bEquipIconHover && !bPrevEquipHover))
		CGameInstance::Get().Play_Sound(TEXT("SE_cursol_CURSOL_SELECT"), 0.5f);

	bool_t isEquipClickDown = 0 != (CGameInstance::Get().Get_DIMouseState(DIM::LB) & 0x80);
	if (m_bEquipIconHover && isEquipClickDown && !m_bPrevEquipClickDown)
		Show_EquipWindow(!m_bEquipWindowOpen);
	m_bPrevEquipClickDown = isEquipClickDown;

	if (m_pTooltipText)
	{
		if (m_bInvenIconHover)
			m_pTooltipText->Set_Text(TEXT("아이템을 확인, 사용합니다"));
		else if (m_bEquipIconHover)
			m_pTooltipText->Set_Text(TEXT("무기, 방어구 등을 장비합니다"));
		else
			m_pTooltipText->Set_Text(TEXT(""));
	}
}

void CMenu::Late_Update(f32_t fTimeDelta)
{
	if (!m_bVisible)
		return;

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CMenu::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	float4x4_t InvenWorldMatrix = Compute_WorldMatrix(m_fInvenIconX, m_fInvenIconY, m_fInvenIconSizeX, m_fInvenIconSizeY);
	if (FAILED(Bind_ShaderResources_Icon(m_pTextureCom_Inven_Icon, InvenWorldMatrix,
		m_bInvenIconHover ? g_vInvenIconUVOffset_Selected : g_vInvenIconUVOffset_Empty,
		m_bInvenIconHover ? g_vInvenIconUVScale_Selected : g_vInvenIconUVScale_Empty)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	float4x4_t EquipWorldMatrix = Compute_WorldMatrix(m_fEquipIconX, m_fEquipIconY, m_fEquipIconSizeX, m_fEquipIconSizeY);
	if (FAILED(Bind_ShaderResources_Icon(m_pTextureCom_Equip_Icon, EquipWorldMatrix,
		m_bEquipIconHover ? g_vEquipIconUVOffset_Selected : g_vEquipIconUVOffset_Empty,
		m_bEquipIconHover ? g_vEquipIconUVScale_Selected : g_vEquipIconUVScale_Empty)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

void CMenu::Set_InvenIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	m_fInvenIconX = fX;
	m_fInvenIconY = fY;
	m_fInvenIconSizeX = fSizeX;
	m_fInvenIconSizeY = fSizeY;
}

void CMenu::Set_EquipIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	m_fEquipIconX = fX;
	m_fEquipIconY = fY;
	m_fEquipIconSizeX = fSizeX;
	m_fEquipIconSizeY = fSizeY;
}

void CMenu::Set_Visible(bool_t bVisible)
{
	m_bVisible = bVisible;

	/* 열고 닫는 효과음은 유저 토글(Player::Update_Menu)에서 재생한다.
	   여기서 내면 레벨 시작 시 초기 숨김에도 캔슬음이 울린다. */
	if (!m_bVisible)
	{
		if (m_pTooltipText)
			m_pTooltipText->Set_Text(TEXT(""));

		Show_EquipWindow(false);
	}
}

void CMenu::Show_EquipWindow(bool_t bShow)
{
	bool_t bWasOpen = m_bEquipWindowOpen;
	m_bEquipWindowOpen = bShow;

	if (m_pEquipWindowFrame)
		m_pEquipWindowFrame->Set_Visible(bShow);

	/* 닫힘→열림 전환에서만 1회 재생 */
	if (bShow && !bWasOpen)
		CGameInstance::Get().Play_Sound(TEXT("SE_cursol_CURSOL_OK"));
}

void CMenu::Set_EquipWindowFrame(shared_ptr<CEquip_Window> pEquipWindowFrame)
{
	m_pEquipWindowFrame = pEquipWindowFrame;

	if (m_pEquipWindowFrame)
		m_pEquipWindowFrame->Set_Visible(m_bEquipWindowOpen);
}

HRESULT CMenu::Ready_Components()
{
	/* For.Com_Texture_Frame */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu08"), TEXT("Com_Texture_Frame"), m_pTextureCom_Frame)))
		return E_FAIL;

	/* For.Com_Texture_Inven_Icon */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu11"), TEXT("Com_Texture_Inven_Icon"), m_pTextureCom_Inven_Icon)))
		return E_FAIL;

	/* For.Com_Texture_Equip_Icon */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu11"), TEXT("Com_Texture_Equip_Icon"), m_pTextureCom_Equip_Icon)))
		return E_FAIL;

	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CMenu::Bind_ShaderResources()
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

HRESULT CMenu::Bind_ShaderResources_Icon(shared_ptr<CTexture> pTextureCom, const float4x4_t& WorldMatrix, const float2_t& vUVOffset, const float2_t& vUVScale)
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

bool_t CMenu::Check_Hover(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	::POINT ptMouse{};
	GetCursorPos(&ptMouse);
	ScreenToClient(g_hWnd, &ptMouse);

	return ptMouse.x >= fX - fSizeX * 0.5f && ptMouse.x <= fX + fSizeX * 0.5f &&
		ptMouse.y >= fY - fSizeY * 0.5f && ptMouse.y <= fY + fSizeY * 0.5f;
}

unique_ptr<CMenu> CMenu::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CMenu>(new CMenu(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CMenu");

	return move(pInstance);
}

shared_ptr<CPrototype> CMenu::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CMenu>(new CMenu(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CMenu");

	return pInstance;
}
