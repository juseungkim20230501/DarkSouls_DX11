#include "HUD_Fade.h"

#include "GameInstance.h"

namespace
{
	constexpr f32_t g_fFadeInDuration = 4.f;	/* 검정 → 완전 표시까지 걸리는 시간 */
}

CHUD_Fade::CHUD_Fade(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject{ pDevice, pContext }
{
}

CHUD_Fade::~CHUD_Fade()
{
}

HRESULT CHUD_Fade::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHUD_Fade::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_fAlpha = 1.f;	/* 시작은 완전 검정 */

	return S_OK;
}

void CHUD_Fade::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Fade::Update(f32_t fTimeDelta)
{
	if (m_bDone)
		return;

	m_fElapsed += fTimeDelta;
	m_fAlpha = max(0.f, 1.f - m_fElapsed / g_fFadeInDuration);

	if (m_fElapsed >= g_fFadeInDuration)
	{
		m_bDone = true;
		m_bVisible = false;

		if (m_OnComplete)
			m_OnComplete();
	}
}

void CHUD_Fade::Late_Update(f32_t fTimeDelta)
{
	if (!m_bVisible)
		return;

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CHUD_Fade::Render()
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

HRESULT CHUD_Fade::Ready_Components()
{
	/* For.Com_Texture (검정 텍스처) */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Black"), TEXT("Com_Texture"), m_pTextureCom)))
		return E_FAIL;

	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CHUD_Fade::Bind_ShaderResources()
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

unique_ptr<CHUD_Fade> CHUD_Fade::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CHUD_Fade>(new CHUD_Fade(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CHUD_Fade");

	return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Fade::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CHUD_Fade>(new CHUD_Fade(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CHUD_Fade");

	return pInstance;
}
