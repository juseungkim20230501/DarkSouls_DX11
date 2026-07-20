#include "MainApp.h"
#include "GameInstance.h"

#include "Level_Loading.h"
#include "Text.h"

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

    if (FAILED(Start_Level(LEVEL::LOGO)))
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

    /* For.Prototype_Component_Texture_DSFont24_* (23 glyph atlas pages, used game-wide) */
    for (uint32_t i = 0; i < CText::PAGE_COUNT; ++i)
    {
        wstring_t strProtoTag = TEXT("Prototype_Component_Texture_DSFont24_");
        strProtoTag += CText::s_PageNames[i];

        wstring_t strPath = TEXT("../Bin/Resources/Fonts/DSFont24_");
        strPath += CText::s_PageNames[i];
        strPath += TEXT(".dds");

        if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), strProtoTag,
            CTexture::Create(m_pDevice, m_pContext, strPath.c_str(), 1))))
            return E_FAIL;
    }

    /* For. Prototype_GameObject_Text */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
        CText::Create(m_pDevice, m_pContext))))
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
