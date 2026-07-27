#include "Button.h"

#include "GameInstance.h"

CButton::CButton(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CUIObject { pDevice, pContext }
{
}

CButton::~CButton()
{
}

HRESULT CButton::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CButton::Initialize(void* pArg)
{
    auto pDesc = static_cast<BUTTON_DESC*>(pArg);

    m_OnClick = pDesc->OnClick;

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    return S_OK;
}

void CButton::Priority_Update(f32_t fTimeDelta)
{
}

void CButton::Update(f32_t fTimeDelta)
{
    __super::Update_FadeIn(fTimeDelta);

    bool_t isHover = Update_Hover();

    if (isHover && CGameInstance::Get().Get_DIMouseState(DIM::LB) & 0x80)
    {
        if (m_OnClick)
        {
            CGameInstance::Get().Play_Sound(TEXT("SE_GAMESTART"), 0.5f);
            m_OnClick();
        }
    }
}

void CButton::Late_Update(f32_t fTimeDelta)
{
    CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CButton::Render()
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

bool_t CButton::Update_Hover()
{
    ::POINT ptMouse{};
    GetCursorPos(&ptMouse);
    ScreenToClient(g_hWnd, &ptMouse);

    if (ptMouse.x >= m_fX - m_fSizeX * 0.5f &&
        ptMouse.x <= m_fX + m_fSizeX * 0.5f &&
        ptMouse.y >= m_fY - m_fSizeY * 0.5f &&
        ptMouse.y <= m_fY + m_fSizeY * 0.5f)
    {
        m_iTextureIndex = 1;

        if (!m_isHovered)
        {
            m_isHovered = true;
            CGameInstance::Get().Play_Sound(TEXT("SE_cursol_CURSOL_SELECT"), 0.5f);
        }

        return true;
    }
    else
    {
        m_iTextureIndex = 0;
        m_isHovered = false;
        return false;
    }
}

HRESULT CButton::Ready_Components()
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::LOGO), TEXT("Prototype_Component_Texture_Button"), TEXT("Com_Texture"), m_pTextureCom)))
        return E_FAIL;

    /* For.Com_Shader */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
        return E_FAIL;

    /* For.Com_VIBuffer */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
        return E_FAIL;

    return S_OK;
}

HRESULT CButton::Bind_ShaderResources()
{
    if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
        return E_FAIL;

    if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
        return E_FAIL;

    if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
        return E_FAIL;

    if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", m_iTextureIndex)))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(f32_t))))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVOffset", &m_vUVOffset, sizeof(float2_t))))
        return E_FAIL;

    if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVScale", &m_vUVScale, sizeof(float2_t))))
        return E_FAIL;

    return S_OK;
}

unique_ptr<CButton> CButton::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CButton>(new CButton(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CButton");

    return move(pInstance);
}

shared_ptr<CPrototype> CButton::Clone(void* pArg)
{
    auto pInstance = shared_ptr<CButton>(new CButton(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CButton");

    return pInstance;
}