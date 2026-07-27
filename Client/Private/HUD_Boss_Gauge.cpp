#include "HUD_Boss_Gauge.h"

#include "GameInstance.h"
#include "Text.h"

CHUD_Boss_Gauge::CHUD_Boss_Gauge(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CUIObject{ pDevice, pContext }
{
}

CHUD_Boss_Gauge::~CHUD_Boss_Gauge()
{
}

HRESULT CHUD_Boss_Gauge::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CHUD_Boss_Gauge::Initialize(void* pArg)
{
    auto pDesc = static_cast<HUD_BOSS_GAUGE_DESC*>(pArg);

    m_vFillUVOffset = pDesc->vFillUVOffset;
    m_vFillUVScale = pDesc->vFillUVScale;
    m_fNameX = pDesc->fNameX;
    m_fNameY = pDesc->fNameY;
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

void CHUD_Boss_Gauge::Priority_Update(f32_t fTimeDelta)
{
}

void CHUD_Boss_Gauge::Update(f32_t fTimeDelta)
{
    if (m_pNameTextCom)
        m_pNameTextCom->Update(fTimeDelta);
}

void CHUD_Boss_Gauge::Late_Update(f32_t fTimeDelta)
{
    if (!m_bVisible)
        return;

    CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));

    if (m_pNameTextCom)
        m_pNameTextCom->Late_Update(fTimeDelta);
}

HRESULT CHUD_Boss_Gauge::Render()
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

void CHUD_Boss_Gauge::Set_FillRatio(f32_t fFillRatio)
{
    m_fFillRatio = fFillRatio;
}

void CHUD_Boss_Gauge::Set_FillRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
    m_fFillX = fX;
    m_fFillY = fY;
    m_fFillSizeX = fSizeX;
    m_fFillSizeY = fSizeY;
}

void CHUD_Boss_Gauge::Set_Name(const wstring_t& strName)
{
    if (m_pNameTextCom)
        m_pNameTextCom->Set_Text(strName);
}

void CHUD_Boss_Gauge::Set_NamePosition(f32_t fX, f32_t fY)
{
    m_fNameX = fX;
    m_fNameY = fY;

    if (m_pNameTextCom)
        m_pNameTextCom->Set_Position(fX, fY);
}

HRESULT CHUD_Boss_Gauge::Ready_Components()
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

    CText::TEXT_DESC NameDesc{};
    NameDesc.fX = m_fNameX;
    NameDesc.fY = m_fNameY;
    NameDesc.fScale = 0.6f;

    m_pNameTextCom = dynamic_pointer_cast<CText>(CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"), &NameDesc));

    if (!m_pNameTextCom)
        return E_FAIL;

    return S_OK;
}

HRESULT CHUD_Boss_Gauge::Bind_ShaderResources_Fill()
{
    /* frame과 별개 크기/위치로 움직여야 하므로 m_pTransformCom(프레임 사각형)을 쓰지 않고 자체 월드행렬을 계산 */
    float4x4_t FillWorldMatrix = Compute_WorldMatrix(m_fFillX, m_fFillY, m_fFillSizeX, m_fFillSizeY);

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

HRESULT CHUD_Boss_Gauge::Bind_ShaderResources_Frame()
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

unique_ptr<CHUD_Boss_Gauge> CHUD_Boss_Gauge::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CHUD_Boss_Gauge>(new CHUD_Boss_Gauge(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CHUD_Boss_Gauge");

    return move(pInstance);
}

shared_ptr<CPrototype> CHUD_Boss_Gauge::Clone(void* pArg)
{
    auto pInstance = shared_ptr<CHUD_Boss_Gauge>(new CHUD_Boss_Gauge(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CHUD_Boss_Gauge");

    return pInstance;
}
