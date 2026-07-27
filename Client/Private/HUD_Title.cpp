#include "HUD_Title.h"

#include "GameInstance.h"

namespace
{
	constexpr f32_t g_fFadeInDuration  = 1.f;	/* 서서히 나타나는 시간 */
	constexpr f32_t g_fHoldDuration    = 3.f;	/* 완전히 보이는 유지 시간 */
	constexpr f32_t g_fFadeOutDuration = 2.5f;	/* 서서히 사라지는 시간 */
}

CHUD_Title::CHUD_Title(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject{ pDevice, pContext }
{
}

CHUD_Title::~CHUD_Title()
{
}

HRESULT CHUD_Title::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHUD_Title::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_fAlpha = 1.f;
	m_bVisible = false;	/* 페이드인 완료 후 Start_Fade에서 표시 */

	return S_OK;
}

void CHUD_Title::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Title::Update(f32_t fTimeDelta)
{
	if (!m_isFading)
		return;

	m_fElapsed += fTimeDelta;

	if (m_fElapsed < g_fFadeInDuration)
		m_fAlpha = m_fElapsed / g_fFadeInDuration;										/* 페이드인 0→1 */
	else if (m_fElapsed < g_fFadeInDuration + g_fHoldDuration)
		m_fAlpha = 1.f;																	/* 유지 */
	else if (m_fElapsed < g_fFadeInDuration + g_fHoldDuration + g_fFadeOutDuration)
		m_fAlpha = 1.f - (m_fElapsed - g_fFadeInDuration - g_fHoldDuration) / g_fFadeOutDuration;	/* 페이드아웃 1→0 */
	else
	{
		m_fAlpha = 0.f;
		m_bVisible = false;
	}
}

void CHUD_Title::Late_Update(f32_t fTimeDelta)
{
	if (!m_bVisible)
		return;

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CHUD_Title::Render()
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

void CHUD_Title::Start_Fade()
{
	m_isFading = true;
	m_fElapsed = 0.f;
	m_fAlpha = 0.f;	/* 0에서 시작해 페이드인 */
	m_bVisible = true;

	CGameInstance::Get().Play_Sound(TEXT("SE_telop"), 0.5f);
}

HRESULT CHUD_Title::Ready_Components()
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu21"), TEXT("Com_Texture"), m_pTextureCom)))
		return E_FAIL;

	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CHUD_Title::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(f32_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVOffset", &m_vUVOffset, sizeof(float2_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVScale", &m_vUVScale, sizeof(float2_t))))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CHUD_Title> CHUD_Title::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CHUD_Title>(new CHUD_Title(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CHUD_Title");

	return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Title::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CHUD_Title>(new CHUD_Title(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CHUD_Title");

	return pInstance;
}
