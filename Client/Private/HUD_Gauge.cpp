#include "HUD_Gauge.h"

#include "GameInstance.h"

CHUD_Gauge::CHUD_Gauge(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CUIObject{ pDevice, pContext }
{
}

CHUD_Gauge::~CHUD_Gauge()
{
}

HRESULT CHUD_Gauge::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CHUD_Gauge::Initialize(void* pArg)
{
    auto pDesc = static_cast<HUD_GAUGE_DESC*>(pArg);

    m_vFillUVOffset = pDesc->vFillUVOffset;
    m_vFillUVScale = pDesc->vFillUVScale;
    m_fFillRatio = pDesc->fFillRatio;

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    m_fAlpha = 1.f;

    return S_OK;
}

void CHUD_Gauge::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Gauge::Update(f32_t fTimeDelta)
{
}

void CHUD_Gauge::Late_Update(f32_t fTimeDelta)
{
    CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CHUD_Gauge::Render()
{
    if (FAILED(Bind_ShaderResources_Fill()))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Bind_Resources()))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Begin(3)))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Render()))
        return E_FAIL;

    if (FAILED(Bind_ShaderResources_Frame()))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Bind_Resources()))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Begin(2)))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Render()))
        return E_FAIL;

    return S_OK;
}

void CHUD_Gauge::Set_FillRatio(f32_t fFillRatio)
{
    m_fFillRatio = fFillRatio;
}

HRESULT CHUD_Gauge::Ready_Components()
{
    /* For.Com_Texture_Frame */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu04"), TEXT("Com_Texture_Frame"), m_pTextureCom_Frame)))
        return E_FAIL;

    /* For.Com_Texture_Fill */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu08"), TEXT("Com_Texture_Fill"), m_pTextureCom_Fill)))
        return E_FAIL;

    /* For.Com_Shader */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
        return E_FAIL;

    /* For.Com_VIBuffer */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
        return E_FAIL;

    return S_OK;
}

HRESULT CHUD_Gauge::Bind_ShaderResources_Fill()
{
    if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
        return E_FAIL;

    if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
        return E_FAIL;

    if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
        return E_FAIL;

    if (FAILED(m_pTextureCom_Fill->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(f32_t))))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVOffset", &m_vFillUVOffset, sizeof(float2_t))))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVScale", &m_vFillUVScale, sizeof(float2_t))))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_fFillRatio", &m_fFillRatio, sizeof(f32_t))))
        return E_FAIL;

    return S_OK;
}

HRESULT CHUD_Gauge::Bind_ShaderResources_Frame()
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

unique_ptr<CHUD_Gauge> CHUD_Gauge::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CHUD_Gauge>(new CHUD_Gauge(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CHUD_Gauge");

    return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Gauge::Clone(void* pArg)
{
    auto pInstance = shared_ptr<CHUD_Gauge>(new CHUD_Gauge(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CHUD_Gauge");

    return pInstance;
}
