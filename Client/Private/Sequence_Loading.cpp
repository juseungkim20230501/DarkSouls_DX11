#include "Sequence_Loading.h"

#include "GameInstance.h"

CSequence_Loading::CSequence_Loading(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CUIObject { pDevice, pContext }
{
}

CSequence_Loading::~CSequence_Loading()
{
}

HRESULT CSequence_Loading::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CSequence_Loading::Initialize(void* pArg)
{
    auto pDesc = static_cast<SEQUENCE_LOADING_DESC*>(pArg);

    pDesc->fSizeX = 128.f;
    pDesc->fSizeY = 128.f;
    pDesc->fX = 150.f;
    pDesc->fY = 600.f;
    m_iNumRows = pDesc->iNumRows;
    m_iNumCols = pDesc->iNumCols;
    m_iMaxFrame = m_iNumCols * m_iNumRows;
    m_fFrameSpeed = 1.f / 24.f;

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    return S_OK;
}

void CSequence_Loading::Priority_Update(f32_t fTimeDelta)
{
}

void CSequence_Loading::Update(f32_t fTimeDelta)
{
    Update_Frame(fTimeDelta);
}

void CSequence_Loading::Late_Update(f32_t fTimeDelta)
{
    CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CSequence_Loading::Render()
{
    if (FAILED(Bind_ShaderResources()))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Bind_Resources()))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Begin(1)))
        return E_FAIL;

    if (FAILED(m_pVIBufferCom->Render()))
        return E_FAIL;

    return S_OK;
}

HRESULT CSequence_Loading::Ready_Components()
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::LOADING), TEXT("Prototype_Component_Texture_Sequence_Loading"), TEXT("Com_Texture"), m_pTextureCom)))
        return E_FAIL;

    /* For.Com_Shader */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
        return E_FAIL;

    /* For.Com_VIBuffer */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
        return E_FAIL;

    return S_OK;
}

HRESULT CSequence_Loading::Bind_ShaderResources()
{
    if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
        return E_FAIL;

    if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
        return E_FAIL;

    if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
        return E_FAIL;

    if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_iCurFrame", &m_iCurFrame, sizeof(uint32_t))))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_iNumCols", &m_iNumCols, sizeof(uint32_t))))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_iNumRows", &m_iNumRows, sizeof(uint32_t))))
        return E_FAIL;

    return S_OK;
}

void CSequence_Loading::Update_Frame(f32_t fTimeDelta)
{
    m_fFrameAcc += fTimeDelta;

    if (m_fFrameAcc >= m_fFrameSpeed)
    {
        m_fFrameAcc -= m_fFrameSpeed;
        m_iCurFrame = (m_iCurFrame + 1) % m_iMaxFrame;
    }
}

unique_ptr<CSequence_Loading> CSequence_Loading::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CSequence_Loading>(new CSequence_Loading(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CSequence_Loading");

    return move(pInstance);
}

shared_ptr<CPrototype> CSequence_Loading::Clone(void* pArg)
{
    auto pInstance = shared_ptr<CSequence_Loading>(new CSequence_Loading(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CSequence_Loading");

    return pInstance;
}
