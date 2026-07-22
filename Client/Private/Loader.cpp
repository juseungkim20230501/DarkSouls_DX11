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

    lstrcpy(m_szLoadingText, TEXT("Shader Loading..."));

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

    lstrcpy(m_szLoadingText, TEXT("Navigation Loading..."));
    /* For.Prototype_Component_Navigation */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Navigation"),
        CNavigation::Create(m_pDevice, m_pContext, "../Bin/Data/NavMesh.dat", PreTransformMatrix, "../Bin/Data/NavNeighbor.dat"))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Collider Loading..."));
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

    lstrcpy(m_szLoadingText, TEXT("Collision Loading..."));
    /* For.Prototype_Component_Collision */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collision"),
        CCollision::Create(m_pDevice, m_pContext, "../Bin/Data/Collision.dat", PreTransformMatrix))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("Prototype Loading..."));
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