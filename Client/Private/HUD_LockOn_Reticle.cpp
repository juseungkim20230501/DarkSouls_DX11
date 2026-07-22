#include "HUD_LockOn_Reticle.h"

#include "GameInstance.h"

CHUD_LockOn_Reticle::CHUD_LockOn_Reticle(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CUIObject{ pDevice, pContext }
{
}

CHUD_LockOn_Reticle::~CHUD_LockOn_Reticle()
{
}

HRESULT CHUD_LockOn_Reticle::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CHUD_LockOn_Reticle::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    m_fAlpha = 1.f;
    m_bVisible = false;

    return S_OK;
}

void CHUD_LockOn_Reticle::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_LockOn_Reticle::Update(f32_t fTimeDelta)
{
}

void CHUD_LockOn_Reticle::Late_Update(f32_t fTimeDelta)
{
    if (!m_bVisible)
        return;

    CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CHUD_LockOn_Reticle::Render()
{
    if (FAILED(Bind_ShaderResources()))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Bind_Resources()))
        return E_FAIL;

    /* 검은 배경 텍스처라 가산 블렌드 패스로 그림 — 검은 부분은 더해도 안 보이고 밝은 라인만 남음 */
    if (FAILED(m_pShaderCom->Begin(4)))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Render()))
        return E_FAIL;

    return S_OK;
}

void CHUD_LockOn_Reticle::Set_Anchor(f32_t fX, f32_t fY)
{
    m_fAnchorX = fX;
    m_fAnchorY = fY;
}

HRESULT CHUD_LockOn_Reticle::Ready_Components()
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

HRESULT CHUD_LockOn_Reticle::Bind_ShaderResources()
{
    /* Set_Anchor()로 매 프레임 위치가 바뀌므로 m_pTransformCom 대신 자체 월드행렬을 계산 */
    float4x4_t WorldMatrix = Compute_WorldMatrix(m_fAnchorX + m_fX, m_fAnchorY + m_fY, m_fSizeX, m_fSizeY);

    if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &WorldMatrix)))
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

unique_ptr<CHUD_LockOn_Reticle> CHUD_LockOn_Reticle::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CHUD_LockOn_Reticle>(new CHUD_LockOn_Reticle(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CHUD_LockOn_Reticle");

    return move(pInstance);
}

shared_ptr<CPrototype> CHUD_LockOn_Reticle::Clone(void* pArg)
{
    auto pInstance = shared_ptr<CHUD_LockOn_Reticle>(new CHUD_LockOn_Reticle(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CHUD_LockOn_Reticle");

    return pInstance;
}
