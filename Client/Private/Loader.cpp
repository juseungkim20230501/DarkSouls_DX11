#include "Loader.h"

#include "Map.h"
#include "Breakable_Floor.h"
#include "Breakable_Wall.h"
#include "Breakable_Balcony.h"
#include "Bonfire.h"
#include "Torch.h"
#include "Wrecking_Ball.h"
#include "Ladder.h"
#include "Cell_Gate.h"
#include "Big_Gate.h"
#include "Shutter_Gate.h"
#include "Stone_Gate.h"
#include "Elite_Knight.h"
#include "Item.h"
#include "Effect_Particle.h"

#include "Button.h"
#include "Terrain.h"
#include "BackGround.h"

#include "Camera_Free.h"
#include "Camera_Player.h"

#include "HUD_Equip.h"
#include "HUD_Gauge.h"
#include "HUD_Boss_Gauge.h"
#include "HUD_Monster_Gauge.h"
#include "HUD_LockOn_Reticle.h"
#include "HUD_Icon.h"
#include "HUD_Interact.h"
#include "HUD_Gain.h"
#include "HUD_Title.h"
#include "HUD_Fade.h"
#include "HUD_Slot_Icon.h"
#include "Menu.h"
#include "Equip_Window.h"

#include "Player.h"
#include "Body_Player.h"
#include "Head_Player.h"
#include "Arm_Player.h"
#include "Leg_Player.h"

#include "Weapon.h"
#include "Shield.h"

#include "Asylum_Demon.h"
#include "Hollow.h"
#include "Arrow.h"

#include "GameInstance.h"

CLoader::CLoader(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : m_pDevice { pDevice }
    , m_pContext { pContext }
{
}

CLoader::~CLoader()
{
    Free();
}

uint32_t APIENTRY ThreadMain(void* pArg)
{
    if (FAILED(CoInitializeEx(nullptr, COINITBASE_MULTITHREADED)))
        return 1;

    auto pLoader = static_cast<CLoader*>(pArg);

    if (FAILED(pLoader->Start_Loading()))
    {
        CoUninitialize();
        return 1;
    }

    CoUninitialize();

    return 0;
}

HRESULT CLoader::Initialize(LEVEL eNextLevelID)
{
    m_eNextLevelID = eNextLevelID;

    InitializeCriticalSection(&m_CriticalSection);

    m_hThread = (HANDLE)_beginthreadex(nullptr, 0, ThreadMain, this, 0, nullptr);

    if (m_hThread == 0)
        return E_FAIL;

    return S_OK;
}

HRESULT CLoader::Start_Loading()
{
    EnterCriticalSection(&m_CriticalSection);

    HRESULT hr = {};

    switch (m_eNextLevelID)
    {
    case Client::LEVEL::LOGO:
        hr = Ready_For_Level_Logo();
        break;

    case Client::LEVEL::GAMEPLAY:
        hr = Ready_For_Level_GamePlay();
        break;

    case Client::LEVEL::TOOL:
        hr = Ready_For_Level_Tool();
        break;
    }

    LeaveCriticalSection(&m_CriticalSection);

    if (FAILED(hr))
        return E_FAIL;

    return S_OK;
}

#ifdef _DEBUG
void CLoader::Print_Text()
{
    SetWindowText(g_hWnd, m_szLoadingText);
}
#endif // _DEBUG

HRESULT CLoader::Ready_For_Level_Logo()
{
    lstrcpy(m_szLoadingText, TEXT("Texture Loading..."));
    /* For. Prototype_Component_Texture_BackGround */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOGO), TEXT("Prototype_Component_Texture_BackGround"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Logo/clearscreen_bg.dds"), 1))))
        return E_FAIL;

    /* For. Prototype_Component_Texture_Button */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOGO), TEXT("Prototype_Component_Texture_Button"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Logo/clearscreen_button%d.dds"), 2))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Model Loading..."));

    lstrcpy(m_szLoadingText, TEXT("Sound Loading..."));
    /* For. BGM_Title */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("BGM_Title"), TEXT("../Bin/Resources/Sounds/BGM/Title.wav"))))
        return E_FAIL;

    /* For. SE_cursol_CURSOL_OK */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_cursol_CURSOL_OK"), TEXT("../Bin/Resources/Sounds/SE/cursol_CURSOL_OK.wav"))))
        return E_FAIL;

    /* For. SE_cursol_CURSOL_CANCEL */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_cursol_CURSOL_CANCEL"), TEXT("../Bin/Resources/Sounds/SE/cursol_CURSOL_CANCEL.wav"))))
        return E_FAIL;

    /* For. SE_cursol_CURSOL_SELECT */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_cursol_CURSOL_SELECT"), TEXT("../Bin/Resources/Sounds/SE/cursol_CURSOL_SELECT.wav"))))
        return E_FAIL;

    /* For. SE_GAMESTART */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_GAMESTART"), TEXT("../Bin/Resources/Sounds/SE/GAMESTART.wav"))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Shader Loading..."));

    lstrcpy(m_szLoadingText, TEXT("Prototype Loading..."));
    /* For. Prototype_GameObject_BackGround */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOGO), TEXT("Prototype_GameObject_BackGround"),
        CBackGround::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Button */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOGO), TEXT("Prototype_GameObject_Button"),
        CButton::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Loading Complete"));

    m_isFinished = true;

    return S_OK;
}

HRESULT CLoader::Ready_For_Level_GamePlay()
{
    lstrcpy(m_szLoadingText, TEXT("Texture Loading..."));

#pragma region TEXTURE
    /* For.Prototype_Component_Texture_Glow */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Glow"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Glow/s20012.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Glow_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Glow_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Glow/s20003.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Glow_3 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Glow_3"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Glow/s01049.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Torch */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Torch"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Torch/Torch.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Spark */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Spark"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Spark/s01040.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Spark_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Spark_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Spark/s00014.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Blood */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Blood"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Blood/s00006.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Blood_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Blood_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Blood/s71013.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Dust */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Dust"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Dust/s61630.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Fragment */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Fragment"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Fragment/s93011.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Ashes */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Ashes"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Ashes/s00402.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Ashes_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Ashes_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Ashes/s03004.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu03 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu03"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu03.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu04 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu04"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu04.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu04_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu04_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu04_2.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu07_1 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu07_1"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu07_1.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu08 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu08"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu08.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu11 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu11"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu11.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu12 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu12"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu12.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu21 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu21"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu21.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Icon00 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon00"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Icon00.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Icon20 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon20"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Icon20.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Icon11 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon11"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Icon11.dds"), 1))))
        return E_FAIL;
#pragma endregion
    
    lstrcpy(m_szLoadingText, TEXT("Model Loading..."));

#pragma region MODEL
    matrix_t PreTransformMatrix = XMMatrixScaling(0.01f, 0.01f, 0.01f) * XMMatrixRotationY(XMConvertToRadians(180.f));
    matrix_t EquipmentPreTransformMatrix = XMMatrixScaling(0.01f, 0.01f, 0.01f) * XMMatrixRotationY(XMConvertToRadians(90.f));

    /* For. Prototype_Component_Model_Body_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Body_Player"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Player/BD_A_9500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Head_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Head_Player"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Player/HD_A_9500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Arm_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Arm_Player"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Player/AM_A_9500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Leg_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Leg_Player"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Player/LG_M_9500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Weapon_Straight_Sword_Hilt */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Weapon_Straight_Sword_Hilt"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Weapon/WP_A_0272.bin", EquipmentPreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Weapon_Drake_Sword */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Weapon_Drake_Sword"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Weapon/WP_A_0291.bin", EquipmentPreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Shiled_Spider_Shield */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Shield_Spider_Shield"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Weapon/WP_A_1520.bin", EquipmentPreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_WP_A_1100 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_WP_A_1100"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Weapon/WP_A_1100.bin", EquipmentPreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Asylum_Demon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Asylum_Demon"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Asylum Demon/c2232.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Hollow */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Hollow"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Hollow/c2500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0000B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0000B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0000B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0001B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0001B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0001B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0005B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0005B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0005B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0010B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0010B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0010B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0015B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0015B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0015B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0020B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0020B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0020B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0030B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0030B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0030B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0035B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0035B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0035B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0040B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0040B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0040B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0041B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0041B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0041B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0045B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0045B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0045B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0046B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0046B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0046B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0050B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0050B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0050B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0060B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0060B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0060B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0061B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0061B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0061B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0062B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0062B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0062B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0070B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0070B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0070B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0080B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0080B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0080B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0090B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0090B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0090B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0100B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0100B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0100B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0110B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0110B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0110B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0120B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0120B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0120B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0130B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0130B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0130B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0140B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0140B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0140B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0150B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0150B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0150B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0160B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0160B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0160B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0200B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0200B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0200B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0201B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0201B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0201B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0210B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0210B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0210B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0300B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0300B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0300B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0301B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0301B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0301B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0310B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0310B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0310B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m0320B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0320B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0320B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m5000B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5000B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5000B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m5001B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5001B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5001B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m5010B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5010B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5010B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m5100B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5100B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5100B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m5101B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5101B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5101B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m5200B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5200B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5200B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m5201B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5201B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5201B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m9000B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m9000B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m9000B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m9100B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m9100B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m9100B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_m9999B1A18 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m9999B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m9999B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8510 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8510"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8510.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8520 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8520"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8520.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o0200 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o0200"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o0200.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8530 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8530"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8530.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8500 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8500"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8540 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8540"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8540.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8541 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8541"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8541.bin", XMMatrixScaling(0.01f, 0.01f, 0.01f)))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8542 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8542"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8542.bin", XMMatrixScaling(0.01f, 0.01f, 0.01f)))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8544 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8544"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8544.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8700 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8700"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8700.bin", PreTransformMatrix))))
        return E_FAIL;
#pragma endregion

    lstrcpy(m_szLoadingText, TEXT("Sound Loading..."));

#pragma region SOUND
    /* For. SE_telop */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_telop"), TEXT("../Bin/Resources/Sounds/SE/telop.wav"))))
        return E_FAIL;

    /* For. SE_ITEMGET */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_ITEMGET"), TEXT("../Bin/Resources/Sounds/SE/ITEMGET.wav"))))
        return E_FAIL;

    /* For. SE_Foot_* (재질별 발소리: w=걷기, r=달리기) */
    const tchar_t* pFootMats[] = { TEXT("stone"), TEXT("soil"), TEXT("grass"), TEXT("wood") };
    for (const auto* pMat : pFootMats)
    {
        for (int32_t i = 1; i <= 3; ++i)
        {
            tchar_t szTag[64] = {}, szPath[MAX_PATH] = {};

            swprintf_s(szTag, TEXT("SE_Foot_%s_w%d"), pMat, i);
            swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/SE/foot-%s-w%d.wav"), pMat, i);
            if (FAILED(CGameInstance::Get().Load_Sound(szTag, szPath)))
                return E_FAIL;

            swprintf_s(szTag, TEXT("SE_Foot_%s_r%d"), pMat, i);
            swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/SE/foot-%s-r%d.wav"), pMat, i);
            if (FAILED(CGameInstance::Get().Load_Sound(szTag, szPath)))
                return E_FAIL;
        }

        /* 착지음(-l): 재질별 1개 (백스텝/낙하 착지용) */
        tchar_t szLandTag[64] = {}, szLandPath[MAX_PATH] = {};
        swprintf_s(szLandTag, TEXT("SE_Foot_%s_l"), pMat);
        swprintf_s(szLandPath, TEXT("../Bin/Resources/Sounds/SE/foot-%s-l.wav"), pMat);
        if (FAILED(CGameInstance::Get().Load_Sound(szLandTag, szLandPath)))
            return E_FAIL;
    }

    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_Foot_soil_r4"), TEXT("../Bin/Resources/Sounds/SE/foot-soil-r4.wav"))))
        return E_FAIL;

    /* 철판(asioto-tetuho)은 걷기/달리기 공용, 물(asioto-mizu)은 ho=걷기, sou=달리기 */
    for (int32_t i = 1; i <= 3; ++i)
    {
        tchar_t szTag[64] = {}, szPath[MAX_PATH] = {};

        swprintf_s(szTag, TEXT("SE_Foot_metal_w%d"), i);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/SE/asioto-tetuho%d.wav"), i);
        if (FAILED(CGameInstance::Get().Load_Sound(szTag, szPath)))
            return E_FAIL;

        swprintf_s(szTag, TEXT("SE_Foot_water_r%d"), i);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/SE/asioto-mizu-sou%d.wav"), i);
        if (FAILED(CGameInstance::Get().Load_Sound(szTag, szPath)))
            return E_FAIL;
    }

    for (int32_t i = 1; i <= 4; ++i)
    {
        tchar_t szTag[64] = {}, szPath[MAX_PATH] = {};

        swprintf_s(szTag, TEXT("SE_Foot_water_w%d"), i);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/SE/asioto-mizu-ho%d.wav"), i);
        if (FAILED(CGameInstance::Get().Load_Sound(szTag, szPath)))
            return E_FAIL;
    }

    /* For. Object_m10_door_iron_o */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Object_m10_door_iron_o"), TEXT("../Bin/Resources/Sounds/Object/m10_door_iron_o.wav"))))
        return E_FAIL;

    /* For. SE_torch */
    if (FAILED(CGameInstance::Get().Load_Sound_3D(TEXT("SE_torch"), TEXT("../Bin/Resources/Sounds/SE/torch.wav"))))
        return E_FAIL;

    /* For. Object_smain_superfire */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Object_smain_superfire"), TEXT("../Bin/Resources/Sounds/Object/smain_superfire.wav"))))
        return E_FAIL;

    /* For. SE_soulfire*/
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_soulfire"), TEXT("../Bin/Resources/Sounds/SE/soulfire.wav"))))
        return E_FAIL;

    /* For. Object_sm18_o8300door */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Object_sm18_o8300door"), TEXT("../Bin/Resources/Sounds/Object/sm18_o8300door.wav"))))
        return E_FAIL;

    /* For. Object_m15_cage2door */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Object_m15_cage2door"), TEXT("../Bin/Resources/Sounds/Object/m15_cage2door.wav"))))
        return E_FAIL;

    /* For. BGM_m180100001 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("BGM_m180100001"), TEXT("../Bin/Resources/Sounds/BGM/m180100001.wav"))))
        return E_FAIL;

    /* For. Voice_Oscar_0 ~ 7 */
    for (int32_t i = 0; i < 8; ++i)
    {
        tchar_t szTag[32] = {}, szPath[MAX_PATH] = {};
        swprintf_s(szTag, TEXT("Voice_Oscar_%d"), i);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/Voice/Oscar/Oscar_%d.wav"), i);
        if (FAILED(CGameInstance::Get().Load_Sound(szTag, szPath)))
            return E_FAIL;
    }

    /* For. SE_EST-drink */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_EST-drink"), TEXT("../Bin/Resources/Sounds/SE/EST-drink.wav"))))
        return E_FAIL;

    /* For. SE_body-armor-rolling */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_body-armor-rolling"), TEXT("../Bin/Resources/Sounds/SE/body-armor-rolling.wav"))))
        return E_FAIL;

    /* For. SE_body-armor-1 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_body-armor-1"), TEXT("../Bin/Resources/Sounds/SE/body-armor-1.wav"))))
        return E_FAIL;

    /* For. SE_body-armor-2 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_body-armor-2"), TEXT("../Bin/Resources/Sounds/SE/body-armor-2.wav"))))
        return E_FAIL;

    /* For. SE_spark */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_spark"), TEXT("../Bin/Resources/Sounds/SE/spark.WAV"))))
        return E_FAIL;

    /* For. SE_sparkx */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_sparkx"), TEXT("../Bin/Resources/Sounds/SE/sparkx.WAV"))))
        return E_FAIL;

    /* For. SE_sparkxx */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_sparkxx"), TEXT("../Bin/Resources/Sounds/SE/sparkxx.WAV"))))
        return E_FAIL;

    /* 패리→리포스트(처형) 사운드 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_kill-success"), TEXT("../Bin/Resources/Sounds/SE/kill-success.wav"))))
        return E_FAIL;   /* 패리 성공 신호 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_kill-pre"), TEXT("../Bin/Resources/Sounds/SE/kill-pre.wav"))))
        return E_FAIL;   /* 리포스트 공격 입력 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_kill1"), TEXT("../Bin/Resources/Sounds/SE/kill1.wav"))))
        return E_FAIL;   /* 첫 찌르기 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_kill-kick"), TEXT("../Bin/Resources/Sounds/SE/kill-kick.wav"))))
        return E_FAIL;   /* 발로 차며 칼 빼기 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_kill2"), TEXT("../Bin/Resources/Sounds/SE/kill2.wav"))))
        return E_FAIL;   /* 칼 빼는 소리 */

    /* For. SE_swing-sword */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_swing-sword"), TEXT("../Bin/Resources/Sounds/SE/swing-sword.wav"))))
        return E_FAIL;

    /* For. SE_swing-sword2 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_swing-sword2"), TEXT("../Bin/Resources/Sounds/SE/swing-sword2.wav"))))
        return E_FAIL;

    /* For. SE_hit_iron-cut-meat */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_hit_iron-cut-meat"), TEXT("../Bin/Resources/Sounds/SE/hit_iron-cut-meat.wav"))))
        return E_FAIL;

    /* For. SE_hit_iron-cut-meat2 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("SE_hit_iron-cut-meat2"), TEXT("../Bin/Resources/Sounds/SE/hit_iron-cut-meat2.wav"))))
        return E_FAIL;

    /* For. BGM_Wind */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("BGM_Wind"), TEXT("../Bin/Resources/Sounds/BGM/Wind.wav"))))
        return E_FAIL;

    /* Wrecking Ball(o8530) — 3D. round는 볼 따라다니는 루프, hit는 벽 충돌 원샷 */
    if (FAILED(CGameInstance::Get().Load_Sound_3D(TEXT("SE_o8530_round"), TEXT("../Bin/Resources/Sounds/Object/o8530_round.wav"))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Load_Sound_3D(TEXT("SE_o8530_hit"), TEXT("../Bin/Resources/Sounds/Object/o8530_hit.wav"))))
        return E_FAIL;

    /* For. SE_bow-stance1 / shot1 — 활 홀로우 원거리 공격이라 3D */
    if (FAILED(CGameInstance::Get().Load_Sound_3D(TEXT("SE_bow-stance1"), TEXT("../Bin/Resources/Sounds/SE/bow-stance1.wav"))))
        return E_FAIL;

    if (FAILED(CGameInstance::Get().Load_Sound_3D(TEXT("SE_bow-shot1"), TEXT("../Bin/Resources/Sounds/SE/bow-shot1.wav"))))
        return E_FAIL;

    /* 플레이어 피격 신음 (보스 넉백 시, 본인 목소리라 2D) */
    for (int32_t i = 1; i <= 3; ++i)
    {
        tchar_t szTag[48] = {}, szPath[MAX_PATH] = {};
        swprintf_s(szTag, TEXT("SE_player_damage%d"), i);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/SE/player_m_voice-m-damage-m-%d.wav"), i);
        if (FAILED(CGameInstance::Get().Load_Sound(szTag, szPath)))
            return E_FAIL;
    }

    /* 갑옷 피격음 (홀로우/화살에 맞을 때, 쇠-쇠 타격 2D). 파일명은 iron, iron2, iron3 */
    const tchar_t* pIronHitFiles[] = { TEXT("hit_iron-cut-iron"), TEXT("hit_iron-cut-iron2"), TEXT("hit_iron-cut-iron3") };
    for (int32_t i = 0; i < 3; ++i)
    {
        tchar_t szTag[48] = {}, szPath[MAX_PATH] = {};
        swprintf_s(szTag, TEXT("SE_player_ironhit%d"), i + 1);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/SE/%s.wav"), pIronHitFiles[i]);
        if (FAILED(CGameInstance::Get().Load_Sound(szTag, szPath)))
            return E_FAIL;
    }

    #pragma region C2232
    /* For. Chr_c2232_damage1 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_damage1"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_damage1.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_damage2 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_damage2"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_damage2.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_damage3 */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_damage3"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_damage3.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_dokan */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_dokan"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_dokan.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_foot */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_foot"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_foot.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_land */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_land"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_land.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_sand */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_sand"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_sand.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_taoreru */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_taoreru"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_taoreru.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_foot_slice */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_foot_slice"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_foot_slice.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_weapon_swing */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_weapon_swing"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_weapon_swing.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_weapon_zimen */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_weapon_zimen"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_weapon_zimen.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_wing */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_wing"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_wing.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_v_ikaku (위협 포효) */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_v_ikaku"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_v_ikaku.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_v_kougeki1 (공격 음성) */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_v_kougeki1"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_v_kougeki1.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_v_kougeki2 (공격 음성) */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_v_kougeki2"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_v_kougeki2.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_v_unari3 (으르렁) */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_v_unari3"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_v_unari3.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_v_sibou (사망 음성) */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_v_sibou"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2232_v_sibou.wav"))))
        return E_FAIL;

    /* For. Chr_c2232_attack (파일명은 c2332_attack) */
    if (FAILED(CGameInstance::Get().Load_Sound(TEXT("Chr_c2232_attack"), TEXT("../Bin/Resources/Sounds/Chr/c2232/c2332_attack.wav"))))
        return E_FAIL;

    #pragma endregion

    #pragma region C2500
    /* Hollow(c2500) — 어그로 범위가 넓어 전부 3D로 로드(원샷 재생). foot/attack/dead */
    for (int32_t i = 1; i <= 4; ++i)
    {
        tchar_t szTag[48] = {}, szPath[MAX_PATH] = {};

        swprintf_s(szTag, TEXT("Chr_c2500_foot%d"), i);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/Chr/c2500/c2500_foot%d.wav"), i);
        if (FAILED(CGameInstance::Get().Load_Sound_3D(szTag, szPath)))
            return E_FAIL;

        swprintf_s(szTag, TEXT("Chr_c2500_dead%d"), i);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/Chr/c2500/c2500_v_dead%d.wav"), i);
        if (FAILED(CGameInstance::Get().Load_Sound_3D(szTag, szPath)))
            return E_FAIL;
    }

    /* 공격 음성 파일명은 v_attack, v_attack2~4 (첫 번째만 숫자 없음) */
    const tchar_t* pAttackFiles[] = { TEXT("v_attack"), TEXT("v_attack2"), TEXT("v_attack3"), TEXT("v_attack4") };
    for (int32_t i = 0; i < 4; ++i)
    {
        tchar_t szTag[48] = {}, szPath[MAX_PATH] = {};
        swprintf_s(szTag, TEXT("Chr_c2500_attack%d"), i + 1);
        swprintf_s(szPath, TEXT("../Bin/Resources/Sounds/Chr/c2500/c2500_%s.wav"), pAttackFiles[i]);
        if (FAILED(CGameInstance::Get().Load_Sound_3D(szTag, szPath)))
            return E_FAIL;
    }
    #pragma endregion



#pragma endregion

    lstrcpy(m_szLoadingText, TEXT("Shader Loading..."));

#pragma region SHADER
    /* For. Prototype_Component_Shader_VtxMesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMesh"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxMesh.hlsl"), VTXMESH::Elements, VTXMESH::iNumElements))))
        return E_FAIL;

    /* For. Prototype_Component_Shader_VtxAnimMesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxAnimMesh.hlsl"), VTXANIMMESH::Elements, VTXANIMMESH::iNumElements))))
        return E_FAIL;

    /* For. Prototype_Component_Shader_VtxMapMesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMapMesh"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxMapMesh.hlsl"), VTXMAPMESH::Elements, VTXMAPMESH::iNumElements))))
        return E_FAIL;

    /* For. Prototype_Component_Shader_VtxInstanceParticlePoint */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxInstanceParticlePoint"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxInstanceParticlePoint.hlsl"), VTXINSTANCE_PARTICLE::Elements, VTXINSTANCE_PARTICLE::iNumElements))))
        return E_FAIL;
#pragma endregion

    lstrcpy(m_szLoadingText, TEXT("Navigation Loading..."));

#pragma region NAVIGATION
    /* For.Prototype_Component_Navigation */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Navigation"),
        CNavigation::Create(m_pDevice, m_pContext, "../Bin/Data/NavMesh.dat", PreTransformMatrix, "../Bin/Data/NavNeighbor.dat"))))
        return E_FAIL;
#pragma endregion

    lstrcpy(m_szLoadingText, TEXT("Collider Loading..."));

#pragma region COLLIDER
    /* For.Prototype_Component_Collider_AABB */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
        CCollider::Create(m_pDevice, m_pContext, COLLIDER::AABB))))
        return E_FAIL;

    /* For.Prototype_Component_Collider_OBB */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_OBB"),
        CCollider::Create(m_pDevice, m_pContext, COLLIDER::OBB))))
        return E_FAIL;

    /* For.Prototype_Component_Collider_Sphere */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
        CCollider::Create(m_pDevice, m_pContext, COLLIDER::SPHERE))))
        return E_FAIL;
#pragma endregion
    
    /* For.Prototype_Component_VIBuffer_Instance_Point */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VIBuffer_Instance_Point"),
        CVIBuffer_Instance_Point::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Collision Loading..."));
    /* For.Prototype_Component_Collision */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collision"),
        CCollision::Create(m_pDevice, m_pContext, "../Bin/Data/Collision.dat", PreTransformMatrix))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Prototype Loading..."));

#pragma region GAMEOBJECT
    /* For. Prototype_GameObject_Map */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
        CMap::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Camera_Free */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Camera_Free"),
        CCamera_Free::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Camera_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Camera_Player"),
        CCamera_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Asylum_Demon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Asylum_Demon"),
        CAsylum_Demon::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Hollow */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Hollow"),
        CHollow::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Arrow */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Arrow"),
        CArrow::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Player"),
        CPlayer::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Body_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Body_Player"),
        CBody_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Head_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Head_Player"),
        CHead_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Arm_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Arm_Player"),
        CArm_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Leg_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Leg_Player"),
        CLeg_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Weapon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Weapon"),
        CWeapon::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Shiled */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Shield"),
        CShield::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Porototype_GameObject_Breakable_Floor */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Floor"),
        CBreakable_Floor::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Porototype_GameObject_Breakable_Wall */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Wall"),
        CBreakable_Wall::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Breakable_Balcony */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Balcony"),
        CBreakable_Balcony::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Porototype_GameObject_Bonfire */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Bonfire"),
        CBonfire::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Torch */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Torch"),
        CTorch::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Wrecking_Ball */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Wrecking_Ball"),
        CWrecking_Ball::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Ladder */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Ladder"),
        CLadder::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Cell_Gate */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Cell_Gate"),
        CCell_Gate::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Big_Gate */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Big_Gate"),
        CBig_Gate::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Shutter_Gate */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Shutter_Gate"),
        CShutter_Gate::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Stone_Gate */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Stone_Gate"),
        CStone_Gate::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Elite_Knight */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Elite_Knight"),
        CElite_Knight::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Item */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Item"),
        CItem::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Effect_Particle */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Effect_Particle"),
        CEffect_Particle::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Equip */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Equip"),
        CHUD_Equip::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Gauge */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gauge"),
        CHUD_Gauge::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Boss_Gauge */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Boss_Gauge"),
        CHUD_Boss_Gauge::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Monster_Gauge */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Monster_Gauge"),
        CHUD_Monster_Gauge::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_LockOn_Reticle */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_LockOn_Reticle"),
        CHUD_LockOn_Reticle::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Icon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Icon"),
        CHUD_Icon::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Slot_Icon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
        CHUD_Slot_Icon::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Interact */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Interact"),
        CHUD_Interact::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Gain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gain"),
        CHUD_Gain::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Title */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Title"),
        CHUD_Title::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. 검정 텍스처 + 페이드인 오버레이 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Black"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/black.png"), 1))))
        return E_FAIL;

    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Fade"),
        CHUD_Fade::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Menu */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Menu"),
        CMenu::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Equip_Window */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Equip_Window"),
        CEquip_Window::Create(m_pDevice, m_pContext))))
        return E_FAIL;
#pragma endregion
    
    lstrcpy(m_szLoadingText, TEXT("Loading Complete"));

    m_isFinished = true;

    return S_OK;
}

HRESULT CLoader::Ready_For_Level_Tool()
{
    lstrcpy(m_szLoadingText, TEXT("Texture Loading..."));
    /* For.Prototype_Component_Texture_Glow */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Glow"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Glow/s20012.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Glow_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Glow_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Glow/s20003.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Glow_3 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Glow_3"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Glow/s01049.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Torch */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Torch"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Torch/Torch.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Spark */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Spark"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Torch/s01040.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Spark_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Spark_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Spark/s00014.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Blood */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Blood"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Blood/s00006.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Blood_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Blood_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Blood/s71013.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Dust */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Dust"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Dust/s61630.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Fragment */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Fragment"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Fragment/s93011.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Ashes */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Ashes"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Ashes/s00402.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Ashes_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Ashes_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Ashes/s03004.dds"), 1))))
        return E_FAIL;

    /* For. Prototype_Component_Texture_BackGround */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::TOOL), TEXT("Prototype_Component_Texture_BackGround"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Logo/clearscreen_bg.dds"), 1))))
        return E_FAIL;

    /* For. Prototype_Component_Texture_Button */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::TOOL), TEXT("Prototype_Component_Texture_Button"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Logo/clearscreen_button%d.dds"), 2))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu03 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu03"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu03.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu04 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu04"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu04.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu04_2 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu04_2"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu04_2.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu07_1 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu07_1"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu07_1.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu08 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu08"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu08.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu11 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu11"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu11.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu12 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu12"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu12.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Menu21 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Menu21"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Menu21.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Icon00 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon00"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Icon00.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Icon20 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon20"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Icon20.dds"), 1))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Icon11 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Icon11"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Icon11.dds"), 1))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Model Loading..."));

    matrix_t PreTransformMatrix = XMMatrixScaling(0.01f, 0.01f, 0.01f) * XMMatrixRotationY(XMConvertToRadians(180.f));

    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0000B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0000B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0001B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0001B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0005B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0005B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0010B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0010B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0015B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0015B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0020B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0020B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0030B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0030B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0035B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0035B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0040B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0040B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0041B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0041B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0045B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0045B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0046B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0046B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0050B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0050B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0060B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0060B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0061B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0061B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0062B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0062B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0070B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0070B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0080B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0080B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0090B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0090B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0100B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0100B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0110B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0110B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0120B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0120B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0130B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0130B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0140B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0140B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0150B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0150B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0160B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0160B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0200B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0200B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0201B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0201B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0210B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0210B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0300B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0300B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0301B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0301B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0310B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0310B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m0320B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m0320B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5000B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5000B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5001B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5001B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5010B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5010B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5100B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5100B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5101B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5101B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5200B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5200B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m5201B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m5201B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m9000B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m9000B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m9100B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m9100B1A18.bin", PreTransformMatrix))))
        return E_FAIL;
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_m9999B1A18"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Map/m9999B1A18.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8510*/
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8510"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8510.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8520*/
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8520"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8520.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o0200*/
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o0200"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o0200.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8530*/
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8530"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8530.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8500*/
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8500"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8540*/
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8540"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8540.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8541*/
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8541"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8541.bin", XMMatrixScaling(0.01f, 0.01f, 0.01f)))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8542 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8542"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8542.bin", XMMatrixScaling(0.01f, 0.01f, 0.01f)))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8544 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8544"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8544.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_o8700 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8700"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Object/o8700.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Hollow */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Hollow"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Hollow/c2500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Asylum_Demon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Asylum_Demon"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Asylum Demon/c2232.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Body_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Body_Player"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Player/BD_A_9500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Head_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Head_Player"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Player/HD_A_9500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Arm_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Arm_Player"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Player/AM_A_9500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Leg_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Leg_Player"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Player/LG_M_9500.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_Model_Weapon_Straight_Sword_Hilt */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Weapon_Straight_Sword_Hilt"),
        CModel::Create(m_pDevice, m_pContext, "../Bin/Resources/Models/Weapon/WP_A_0272.bin", PreTransformMatrix))))
        return E_FAIL;

    /* For. Prototype_Component_VIBuffer_Rect */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::TOOL), TEXT("Prototype_Component_VIBuffer_Rect"),
        CVIBuffer_Rect::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Shader Loading..."));
    /* For. Prototype_Component_Shader_VtxTex */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::TOOL), TEXT("Prototype_Component_Shader_VtxTex"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxTex.hlsl"), VTXTEX::Elements, VTXTEX::iNumElements))))
        return E_FAIL;

    /* For. Prototype_Component_Shader_VtxMesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMesh"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxMesh.hlsl"), VTXMESH::Elements, VTXMESH::iNumElements))))
        return E_FAIL;

    /* For. Prototype_Component_Shader_VtxAnimMesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxAnimMesh.hlsl"), VTXANIMMESH::Elements, VTXANIMMESH::iNumElements))))
        return E_FAIL;

    /* For. Prototype_Component_Shader_VtxMapMesh */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMapMesh"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxMapMesh.hlsl"), VTXMAPMESH::Elements, VTXMAPMESH::iNumElements))))
        return E_FAIL;

    /* For. Prototype_Component_Shader_VtxInstanceParticlePoint */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxInstanceParticlePoint"),
        CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxInstanceParticlePoint.hlsl"), VTXINSTANCE_PARTICLE::Elements, VTXINSTANCE_PARTICLE::iNumElements))))
        return E_FAIL;

    /* For.Prototype_Component_Navigation */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Navigation"),
        CNavigation::Create(m_pDevice, m_pContext, "../Bin/Data/NavMesh.dat", PreTransformMatrix))))
        return E_FAIL;

    /* For.Prototype_Component_Collision */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collision"),
        CCollision::Create(m_pDevice, m_pContext, "../Bin/Data/Collision.dat", PreTransformMatrix))))
        return E_FAIL;

    /* For.Prototype_Component_Collider_AABB */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
        CCollider::Create(m_pDevice, m_pContext, COLLIDER::AABB))))
        return E_FAIL;

    /* For.Prototype_Component_Collider_OBB */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_OBB"),
        CCollider::Create(m_pDevice, m_pContext, COLLIDER::OBB))))
        return E_FAIL;

    /* For.Prototype_Component_Collider_Sphere */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
        CCollider::Create(m_pDevice, m_pContext, COLLIDER::SPHERE))))
        return E_FAIL;

    /* For.Prototype_Component_VIBuffer_Instance_Point */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VIBuffer_Instance_Point"),
        CVIBuffer_Instance_Point::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Prototype Loading..."));
    /* For. Prototype_GameObject_Camera_Free */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::TOOL), TEXT("Prototype_GameObject_Camera_Free"),
        CCamera_Free::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_BackGround */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::TOOL), TEXT("Prototype_GameObject_BackGround"),
        CBackGround::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Button */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::TOOL), TEXT("Prototype_GameObject_Button"),
        CButton::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Map */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
        CMap::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Hollow */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Hollow"),
        CHollow::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Asylum_Demon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Asylum_Demon"),
        CAsylum_Demon::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Player"),
        CPlayer::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Body_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Body_Player"),
        CBody_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Head_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Head_Player"),
        CHead_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Arm_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Arm_Player"),
        CArm_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For.Prototype_GameObject_Leg_Player */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Leg_Player"),
        CLeg_Player::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Weapon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Weapon"),
        CWeapon::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Porototype_GameObject_Breakable_Floor */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Floor"),
        CBreakable_Floor::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Porototype_GameObject_Breakable_Floor */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Wall"),
        CBreakable_Wall::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Breakable_Balcony */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Balcony"),
        CBreakable_Balcony::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Porototype_GameObject_Bonfire */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Bonfire"),
        CBonfire::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Torch */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Torch"),
        CTorch::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Wrecking_Ball */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Wrecking_Ball"),
        CWrecking_Ball::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Ladder */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Ladder"),
        CLadder::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Cell_Gate */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Cell_Gate"),
        CCell_Gate::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Big_Gate */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Big_Gate"),
        CBig_Gate::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Shutter_Gate */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Shutter_Gate"),
        CShutter_Gate::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Stone_Gate */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Stone_Gate"),
        CStone_Gate::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Elite_Knight */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Elite_Knight"),
        CElite_Knight::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Item */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Item"),
        CItem::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Effect_Particle */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Effect_Particle"),
        CEffect_Particle::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Equip */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Equip"),
        CHUD_Equip::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Gauge */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gauge"),
        CHUD_Gauge::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Boss_Gauge */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Boss_Gauge"),
        CHUD_Boss_Gauge::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Monster_Gauge */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Monster_Gauge"),
        CHUD_Monster_Gauge::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_LockOn_Reticle */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_LockOn_Reticle"),
        CHUD_LockOn_Reticle::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Icon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Icon"),
        CHUD_Icon::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Slot_Icon */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
        CHUD_Slot_Icon::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Interact */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Interact"),
        CHUD_Interact::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Gain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gain"),
        CHUD_Gain::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_HUD_Title */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Title"),
        CHUD_Title::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. 검정 텍스처 + 페이드인 오버레이 */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Black"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/black.png"), 1))))
        return E_FAIL;

    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Fade"),
        CHUD_Fade::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Menu */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Menu"),
        CMenu::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    /* For. Prototype_GameObject_Equip_Window */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Equip_Window"),
        CEquip_Window::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Loading Complete"));

    m_isFinished = true;

    return S_OK;
}

unique_ptr<CLoader> CLoader::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, LEVEL eNextLevelID)
{
    auto pInstance = unique_ptr<CLoader>(new CLoader(pDevice, pContext));

    if (FAILED(pInstance->Initialize(eNextLevelID)))
    {
        MSG_BOX("Failed to Created : CLoader");
        return nullptr;
    }

    return pInstance;
}

void CLoader::Free()
{
    WaitForSingleObject(m_hThread, INFINITE);

    CloseHandle(m_hThread);

    DeleteCriticalSection(&m_CriticalSection);
}