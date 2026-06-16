#include "MainApp.h"
#include "GameInstance.h"

#include "Level_Loading.h"
#include "Cursor.h"

Client::CMainApp::CMainApp()
{
}

Client::CMainApp::~CMainApp()
{
    Free();
}

HRESULT CMainApp::Initiailize()
{
    ENGINE_DESC EngineDesc{};
    EngineDesc.hInst = g_hInst;
    EngineDesc.hWnd = g_hWnd;
    EngineDesc.eWinMode = WINMODE::WIN;
    EngineDesc.iNumLevels = ETOUI(LEVEL::END);
    EngineDesc.iWinSizeX = g_iWinSizeX;
    EngineDesc.iWinSizeY = g_iWinSizeY;

    if (FAILED(CGameInstance::Get().Initialize_Engine(EngineDesc, m_pDevice, m_pContext)))
        return E_FAIL;

    if (FAILED(Ready_Prototype_For_Static()))
        return E_FAIL;

    if (FAILED(Start_Level(LEVEL::TOOL)))
        return E_FAIL;

    return S_OK;
}

void CMainApp::Update(f32_t fTimeDelta)
{
    CGameInstance::Get().Update_Engine(fTimeDelta);
}

HRESULT CMainApp::Render()
{
    float4_t vClearColor = { 0.f, 0.f, 0.f, 1.f };

    if (FAILED(CGameInstance::Get().Render_Begin(&vClearColor)))
        return E_FAIL;

    if (FAILED(CGameInstance::Get().Render()))
        return E_FAIL;

    if (FAILED(CGameInstance::Get().Render_End()))
        return E_FAIL;

    return S_OK;
}

HRESULT CMainApp::Ready_Prototype_For_Static()
{
    /* For. Prototype_Component_Shader_VtxTex */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxTex.hlsl"), VTXTEX::Elements, VTXTEX::iNumElements))))
        return E_FAIL;

    /* For. Prototype_Component_VIBuffer_Rect */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"),
        CVIBuffer_Rect::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_Component_Texture_Cursor */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Texture_Cursor"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Cursor.png"), 1))))
        return E_FAIL;

    /* For. Prototype_GameObject_Cursor */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Cursor"),
        CCursor::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    return S_OK;
}

HRESULT CMainApp::Start_Level(LEVEL eStartLevelID)
{
    if (FAILED(CGameInstance::Get().Change_Level(ETOUI(LEVEL::LOADING),
        CLevel_Loading::Create(m_pDevice, m_pContext, eStartLevelID))))
        return E_FAIL;

    return S_OK;
}

unique_ptr<CMainApp> CMainApp::Create()
{
    auto pInstance = unique_ptr<CMainApp>(new CMainApp());

    if (FAILED(pInstance->Initiailize()))
    {
        MSG_BOX("Failed to Created : CMainApp");
        return nullptr;
    }

    return pInstance;
}

void CMainApp::Free()
{
    CGameInstance::Get().Release_Engine();
}
