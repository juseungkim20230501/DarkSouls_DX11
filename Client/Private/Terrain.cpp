#include "Terrain.h"

#include "GameInstance.h"

CTerrain::CTerrain(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CGameObject(pDevice, pContext)
{
}

CTerrain::~CTerrain()
{
}

HRESULT CTerrain::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CTerrain::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    return S_OK;
}

void CTerrain::Priority_Update(f32_t fTimeDelta)
{
}

void CTerrain::Update(f32_t fTimeDelta)
{
}

void CTerrain::Late_Update(f32_t fTimeDelta)
{
    CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CTerrain::Render()
{
    if (FAILED(Bind_ShaderResources()))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Bind_Resources()))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Begin(0)))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Render()))
        return E_FAIL;

    return S_OK;
}

HRESULT CTerrain::Ready_Components()
{
    /* For. Com_Texture */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Terrain"),
        TEXT("Com_Texture"), m_pTextureCom)))
        return E_FAIL;

    /* For. Com_Shader */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxNorTex"),
        TEXT("Com_Shader"), m_pShaderCom)))
        return E_FAIL;

    /* For. Com_Buffer */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VIBuffer_Terrain"),
        TEXT("Com_Buffer"), m_pVIBufferCom)))
        return E_FAIL;

    return S_OK;
}

HRESULT CTerrain::Bind_ShaderResources()
{
    if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
        return E_FAIL;

    float4x4_t		ViewMatrix{}, ProjMatrix{};

    XMStoreFloat4x4(&ViewMatrix, XMMatrixLookAtLH(XMVectorSet(0.f, 10.f, -10.f, 1.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), XMVectorSet(0.f, 1.f, 0.f, 0.f)));
    XMStoreFloat4x4(&ProjMatrix, XMMatrixPerspectiveFovLH(XMConvertToRadians(60.f), static_cast<f32_t>(g_iWinSizeX) / g_iWinSizeY, 0.1f, 1000.f));

    m_pShaderCom->Bind_Matrix("g_ViewMatrix", &ViewMatrix);

    m_pShaderCom->Bind_Matrix("g_ProjMatrix", &ProjMatrix);

    if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
        return E_FAIL;

    return S_OK;
}

unique_ptr<CTerrain> CTerrain::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CTerrain>(new CTerrain(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CTerrain");

    return move(pInstance);
}

shared_ptr<CPrototype> CTerrain::Clone(void* pArg)
{
    auto pInstance = unique_ptr<CTerrain>(new CTerrain(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CTerrain");

    return pInstance;
}