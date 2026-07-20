#include "HUD_Equip.h"

#include "GameInstance.h"

CHUD_Equip::CHUD_Equip(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CUIObject{ pDevice, pContext }
{
}

CHUD_Equip::~CHUD_Equip()
{
}

HRESULT CHUD_Equip::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CHUD_Equip::Initialize(void* pArg)
{
    auto pDesc = static_cast<HUD_EQUIP_DESC*>(pArg);

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    m_fAlpha = 1.f;

    return S_OK;
}

void CHUD_Equip::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Equip::Update(f32_t fTimeDelta)
{
}

void CHUD_Equip::Late_Update(f32_t fTimeDelta)
{
    CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CHUD_Equip::Render()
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

HRESULT CHUD_Equip::Ready_Components()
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

HRESULT CHUD_Equip::Bind_ShaderResources()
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

unique_ptr<CHUD_Equip> CHUD_Equip::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CHUD_Equip>(new CHUD_Equip(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CHUD_Equip");

    return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Equip::Clone(void* pArg)
{
    auto pInstance = shared_ptr<CHUD_Equip>(new CHUD_Equip(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CHUD_Equip");

    return pInstance;
}