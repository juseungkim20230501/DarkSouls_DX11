#include "HUD_Monster_Gauge.h"

#include "GameInstance.h"

CHUD_Monster_Gauge::CHUD_Monster_Gauge(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CUIObject{ pDevice, pContext }
{
}

CHUD_Monster_Gauge::~CHUD_Monster_Gauge()
{
}

HRESULT CHUD_Monster_Gauge::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CHUD_Monster_Gauge::Initialize(void* pArg)
{
    auto pDesc = static_cast<HUD_MONSTER_GAUGE_DESC*>(pArg);

    m_vFillUVOffset = pDesc->vFillUVOffset;
    m_vFillUVScale = pDesc->vFillUVScale;
    m_fFillX = pDesc->fFillX;
    m_fFillY = pDesc->fFillY;
    m_fFillSizeX = pDesc->fFillSizeX;
    m_fFillSizeY = pDesc->fFillSizeY;

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    m_fAlpha = 1.f;
    m_fFillRatio = 1.f;
    m_bVisible = false;

    return S_OK;
}

void CHUD_Monster_Gauge::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Monster_Gauge::Update(f32_t fTimeDelta)
{
}

void CHUD_Monster_Gauge::Late_Update(f32_t fTimeDelta)
{
    if (!m_bVisible)
        return;

    CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CHUD_Monster_Gauge::Render()
{
    if (FAILED(Bind_ShaderResources_Frame()))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Bind_Resources()))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Begin(2)))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Render()))
        return E_FAIL;

    if (FAILED(Bind_ShaderResources_Fill()))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Bind_Resources()))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Begin(3)))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Render()))
        return E_FAIL;

    return S_OK;
}

void CHUD_Monster_Gauge::Set_FillRatio(f32_t fFillRatio)
{
    m_fFillRatio = fFillRatio;
}

void CHUD_Monster_Gauge::Set_FillRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
    m_fFillX = fX;
    m_fFillY = fY;
    m_fFillSizeX = fSizeX;
    m_fFillSizeY = fSizeY;
}

void CHUD_Monster_Gauge::Set_Anchor(f32_t fX, f32_t fY)
{
    m_fAnchorX = fX;
    m_fAnchorY = fY;
}

HRESULT CHUD_Monster_Gauge::Ready_Components()
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu08"), TEXT("Com_Texture"), m_pTextureCom)))
        return E_FAIL;

    /* For.Com_Shader */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
        return E_FAIL;

    /* For.Com_VIBuffer */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
        return E_FAIL;

    return S_OK;
}

HRESULT CHUD_Monster_Gauge::Bind_ShaderResources_Fill()
{
    float4x4_t FillWorldMatrix = Compute_WorldMatrix(m_fAnchorX + m_fFillX, m_fAnchorY + m_fFillY, m_fFillSizeX, m_fFillSizeY);

    if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &FillWorldMatrix)))
        return E_FAIL;

    if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
        return E_FAIL;

    if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
        return E_FAIL;

    if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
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

HRESULT CHUD_Monster_Gauge::Bind_ShaderResources_Frame()
{
    float4x4_t FrameWorldMatrix = Compute_WorldMatrix(m_fAnchorX + m_fX, m_fAnchorY + m_fY, m_fSizeX, m_fSizeY);

    if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &FrameWorldMatrix)))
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

unique_ptr<CHUD_Monster_Gauge> CHUD_Monster_Gauge::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CHUD_Monster_Gauge>(new CHUD_Monster_Gauge(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CHUD_Monster_Gauge");

    return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Monster_Gauge::Clone(void* pArg)
{
    auto pInstance = shared_ptr<CHUD_Monster_Gauge>(new CHUD_Monster_Gauge(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CHUD_Monster_Gauge");

    return pInstance;
}
