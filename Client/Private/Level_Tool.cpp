#include "Level_Tool.h"

#include "GameInstance.h"

#include "Camera_Free.h"
#include "Map.h"
#include "Breakable_Wall.h"
#include "Button.h"
#include "Texture.h"

#undef new
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#ifdef _DEBUG
#define new DBG_NEW
#endif

CLevel_Tool::CLevel_Tool(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CLevel { pDevice, pContext }
{
}

CLevel_Tool::~CLevel_Tool()
{
	Free();
}

HRESULT CLevel_Tool::Initialize()
{
	if (FAILED(__super::Initialize()))
		return E_FAIL;

	ImGui::CreateContext();
	ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	ImGui_ImplWin32_Init(g_hWnd);
	ImGui_ImplDX11_Init(m_pDevice.Get(), m_pContext.Get());

	if (FAILED(Ready_Lights()))
		return E_FAIL;

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Map(TEXT("Layer_Map"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Object(TEXT("Layer_Object"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_HUD(TEXT("Layer_UI"))))
		return E_FAIL;

	return S_OK;
}

void CLevel_Tool::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);
}

HRESULT CLevel_Tool::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

#ifdef _DEBUG
	SetWindowText(g_hWnd, TEXT("Level Tool"));
#endif

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	Render_Panel_Spawn();
	Render_Panel_Atlas_Picker();

	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	return S_OK;
}

HRESULT CLevel_Tool::Ready_Lights()
{
	LIGHT_DESC			LightDesc{};
	LightDesc.eType = LIGHT::DIRECTIONAL;
	LightDesc.vDirection = float4_t(1.f, -1.f, -1.f, 0.f);
	LightDesc.vDiffuse = float4_t(1.f, 1.f, 1.f, 1.f);
	LightDesc.vAmbient = float4_t(0.4f, 0.4f, 0.4f, 1.f);
	LightDesc.vSpecular = float4_t(1.f, 1.f, 1.f, 1.f);

	if (FAILED(CGameInstance::Get().Add_Light(LightDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_Camera(const wstring_t& strLayerTag)
{
	CCamera_Free::CAMERA_FREE_DESC CameraDesc{};
	CameraDesc.vEye = float3_t(0.f, 3.f, -5.f);
	CameraDesc.vAt = float3_t(0.f, 1.f, 0.f);
	CameraDesc.fFovY = 60.f;
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 4000.f;
	CameraDesc.fSpeedPerSec = 20.f;
	CameraDesc.fRotationPerSec = 90.f;
	CameraDesc.fMouseSensor = 0.1f;

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::TOOL), TEXT("Prototype_GameObject_Camera_Free"),
		ETOUI(LEVEL::TOOL), strLayerTag, &CameraDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_Map(const wstring_t& strLayerTag)
{
	const wchar_t* mapTags[] = {
		TEXT("Prototype_Component_Model_m0000B1A18"), TEXT("Prototype_Component_Model_m0001B1A18"),
		TEXT("Prototype_Component_Model_m0005B1A18"), TEXT("Prototype_Component_Model_m0010B1A18"),
		TEXT("Prototype_Component_Model_m0015B1A18"), TEXT("Prototype_Component_Model_m0020B1A18"),
		TEXT("Prototype_Component_Model_m0030B1A18"), TEXT("Prototype_Component_Model_m0035B1A18"),
		TEXT("Prototype_Component_Model_m0040B1A18"), TEXT("Prototype_Component_Model_m0041B1A18"),
		TEXT("Prototype_Component_Model_m0045B1A18"), TEXT("Prototype_Component_Model_m0046B1A18"),
		TEXT("Prototype_Component_Model_m0050B1A18"), TEXT("Prototype_Component_Model_m0060B1A18"),
		TEXT("Prototype_Component_Model_m0061B1A18"), TEXT("Prototype_Component_Model_m0062B1A18"),
		TEXT("Prototype_Component_Model_m0070B1A18"), TEXT("Prototype_Component_Model_m0080B1A18"),
		TEXT("Prototype_Component_Model_m0090B1A18"), TEXT("Prototype_Component_Model_m0100B1A18"),
		TEXT("Prototype_Component_Model_m0110B1A18"), TEXT("Prototype_Component_Model_m0120B1A18"),
		TEXT("Prototype_Component_Model_m0130B1A18"), TEXT("Prototype_Component_Model_m0140B1A18"),
		TEXT("Prototype_Component_Model_m0150B1A18"), TEXT("Prototype_Component_Model_m0160B1A18"),
		TEXT("Prototype_Component_Model_m0200B1A18"), TEXT("Prototype_Component_Model_m0201B1A18"),
		TEXT("Prototype_Component_Model_m0210B1A18"), TEXT("Prototype_Component_Model_m0300B1A18"),
		TEXT("Prototype_Component_Model_m0301B1A18"), TEXT("Prototype_Component_Model_m0310B1A18"),
		TEXT("Prototype_Component_Model_m0320B1A18"), TEXT("Prototype_Component_Model_m5000B1A18"),
		TEXT("Prototype_Component_Model_m5001B1A18"), TEXT("Prototype_Component_Model_m5010B1A18"),
		TEXT("Prototype_Component_Model_m5100B1A18"), TEXT("Prototype_Component_Model_m5101B1A18"),
		TEXT("Prototype_Component_Model_m5200B1A18"), TEXT("Prototype_Component_Model_m5201B1A18"),
		TEXT("Prototype_Component_Model_m9000B1A18"), TEXT("Prototype_Component_Model_m9100B1A18"),
		TEXT("Prototype_Component_Model_m9999B1A18"),
	};

	for (const auto* pTag : mapTags)
	{
		CMap::MAP_DESC MapDesc{};
		MapDesc.strModelPrototypeTag = pTag;
		MapDesc.isBlend = (0 == wcscmp(pTag, TEXT("Prototype_Component_Model_m5201B1A18")));
		MapDesc.isPriorityBackground = (0 == wcscmp(pTag, TEXT("Prototype_Component_Model_m9000B1A18")))
			|| (0 == wcscmp(pTag, TEXT("Prototype_Component_Model_m9100B1A18")));

		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
			ETOUI(LEVEL::TOOL), strLayerTag, &MapDesc)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_BackGround(const wstring_t& strLayerTag)
{
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::TOOL), TEXT("Prototype_GameObject_BackGround"),
		ETOUI(LEVEL::TOOL), strLayerTag)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_HUD(const wstring_t& strLayerTag)
{
	m_InputHUDDesc.fSizeX = 300.f;
	m_InputHUDDesc.fSizeY = 252.f;
	m_InputHUDDesc.fX = 170.f;
	m_InputHUDDesc.fY = 575.f;
	m_InputHUDDesc.vUVOffset = { 0.0000f, 0.0000f };
	m_InputHUDDesc.vUVScale  = { 0.2812f, 0.4719f };

	FILE* fp = nullptr;
	fopen_s(&fp, "../Bin/Data/HUD_Equip_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputHUDDesc, sizeof(CHUD_Equip::HUD_EQUIP_DESC), 1, fp);
		fclose(fp);
	}

	shared_ptr<CGameObject> pObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Equip"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputHUDDesc, &pObj)))
		return E_FAIL;

	m_pHUDEquipObject = dynamic_pointer_cast<CHUD_Equip>(pObj);

	m_InputHPGaugeDesc.fSizeX = 250.f;
	m_InputHPGaugeDesc.fSizeY = 21.f;
	m_InputHPGaugeDesc.fX = 150.f;
	m_InputHPGaugeDesc.fY = 630.f;
	m_InputHPGaugeDesc.vUVOffset = { 0.0000f, 0.0000f };
	m_InputHPGaugeDesc.vUVScale  = { 0.3922f, 0.5250f };
	m_InputHPGaugeDesc.vFillUVOffset = { 0.0000f, 0.4719f };
	m_InputHPGaugeDesc.vFillUVScale  = { 0.0703f, 0.0344f };
	m_InputHPGaugeDesc.fFillRatio = 1.f;
	m_InputHPGaugeDesc.fFillX = 150.f;
	m_InputHPGaugeDesc.fFillY = 630.f;
	m_InputHPGaugeDesc.fFillSizeX = 250.f;
	m_InputHPGaugeDesc.fFillSizeY = 21.f;

	fopen_s(&fp, "../Bin/Data/HUD_HPGauge_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputHPGaugeDesc, sizeof(CHUD_Gauge::HUD_GAUGE_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gauge"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputHPGaugeDesc, &pObj)))
		return E_FAIL;

	m_pHPGaugeObject = dynamic_pointer_cast<CHUD_Gauge>(pObj);

	m_InputStaminaGaugeDesc.fSizeX = 250.f;
	m_InputStaminaGaugeDesc.fSizeY = 21.f;
	m_InputStaminaGaugeDesc.fX = 150.f;
	m_InputStaminaGaugeDesc.fY = 660.f;
	m_InputStaminaGaugeDesc.vUVOffset = { 0.0000f, 0.0000f };
	m_InputStaminaGaugeDesc.vUVScale  = { 0.3922f, 0.5250f };
	m_InputStaminaGaugeDesc.vFillUVOffset = { 0.0000f, 0.5312f };
	m_InputStaminaGaugeDesc.vFillUVScale  = { 0.0703f, 0.0344f };
	m_InputStaminaGaugeDesc.fFillRatio = 1.f;
	m_InputStaminaGaugeDesc.fFillX = 150.f;
	m_InputStaminaGaugeDesc.fFillY = 660.f;
	m_InputStaminaGaugeDesc.fFillSizeX = 250.f;
	m_InputStaminaGaugeDesc.fFillSizeY = 21.f;

	fopen_s(&fp, "../Bin/Data/HUD_StaminaGauge_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputStaminaGaugeDesc, sizeof(CHUD_Gauge::HUD_GAUGE_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gauge"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputStaminaGaugeDesc, &pObj)))
		return E_FAIL;

	m_pStaminaGaugeObject = dynamic_pointer_cast<CHUD_Gauge>(pObj);

	m_InputBossGaugeDesc.fSizeX = 600.f;
	m_InputBossGaugeDesc.fSizeY = 24.f;
	m_InputBossGaugeDesc.fX = 640.f;
	m_InputBossGaugeDesc.fY = 60.f;
	m_InputBossGaugeDesc.vUVOffset = { 0.0141f, 0.8438f };
	m_InputBossGaugeDesc.vUVScale  = { 0.6141f, 0.0500f };
	m_InputBossGaugeDesc.vFillUVOffset = { 0.0047f, 0.4750f };
	m_InputBossGaugeDesc.vFillUVScale  = { 0.0609f, 0.0250f };
	m_InputBossGaugeDesc.fNameX = 350.f;
	m_InputBossGaugeDesc.fNameY = 34.f;
	m_InputBossGaugeDesc.fFillX = 640.f;
	m_InputBossGaugeDesc.fFillY = 60.f;
	m_InputBossGaugeDesc.fFillSizeX = 600.f;
	m_InputBossGaugeDesc.fFillSizeY = 24.f;

	fopen_s(&fp, "../Bin/Data/HUD_BossGauge_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputBossGaugeDesc, sizeof(CHUD_Boss_Gauge::HUD_BOSS_GAUGE_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Boss_Gauge"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputBossGaugeDesc, &pObj)))
		return E_FAIL;

	m_pBossGaugeObject = dynamic_pointer_cast<CHUD_Boss_Gauge>(pObj);
	if (m_pBossGaugeObject)
	{
		m_pBossGaugeObject->Set_Name(TEXT("Asylum Demon"));
		m_pBossGaugeObject->Set_Visible(true);
	}

	m_InputMonsterGaugeDesc.fSizeX = 200.f;
	m_InputMonsterGaugeDesc.fSizeY = 20.f;
	m_InputMonsterGaugeDesc.fX = 640.f;
	m_InputMonsterGaugeDesc.fY = 100.f;
	m_InputMonsterGaugeDesc.vUVOffset = { 0.5172f, 0.5688f };
	m_InputMonsterGaugeDesc.vUVScale  = { 0.1063f, 0.0156f };
	m_InputMonsterGaugeDesc.vFillUVOffset = { 0.5172f, 0.5375f };
	m_InputMonsterGaugeDesc.vFillUVScale  = { 0.1031f, 0.0156f };
	m_InputMonsterGaugeDesc.fFillX = 640.f;
	m_InputMonsterGaugeDesc.fFillY = 100.f;
	m_InputMonsterGaugeDesc.fFillSizeX = 200.f;
	m_InputMonsterGaugeDesc.fFillSizeY = 20.f;

	fopen_s(&fp, "../Bin/Data/HUD_MonsterGauge_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputMonsterGaugeDesc, sizeof(CHUD_Monster_Gauge::HUD_MONSTER_GAUGE_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Monster_Gauge"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputMonsterGaugeDesc, &pObj)))
		return E_FAIL;

	m_pMonsterGaugeObject = dynamic_pointer_cast<CHUD_Monster_Gauge>(pObj);
	if (m_pMonsterGaugeObject)
		m_pMonsterGaugeObject->Set_Visible(true);

	m_InputLockOnReticleDesc.fSizeX = 80.f;
	m_InputLockOnReticleDesc.fSizeY = 80.f;
	m_InputLockOnReticleDesc.fX = 640.f;
	m_InputLockOnReticleDesc.fY = 360.f;
	m_InputLockOnReticleDesc.vUVOffset = { 0.2864f, 0.1219f };
	m_InputLockOnReticleDesc.vUVScale  = { 0.0777f, 0.1531f };

	fopen_s(&fp, "../Bin/Data/HUD_LockOnReticle_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputLockOnReticleDesc, sizeof(CHUD_LockOn_Reticle::HUD_LOCKON_RETICLE_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_LockOn_Reticle"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputLockOnReticleDesc, &pObj)))
		return E_FAIL;

	m_pLockOnReticleObject = dynamic_pointer_cast<CHUD_LockOn_Reticle>(pObj);
	if (m_pLockOnReticleObject)
		m_pLockOnReticleObject->Set_Visible(true);

	m_InputHUDIconDesc.fSizeX = 50.f;
	m_InputHUDIconDesc.fSizeY = 50.f;
	m_InputHUDIconDesc.fX = 40.f;
	m_InputHUDIconDesc.fY = 645.f;
	m_InputHUDIconDesc.vUVOffset = { 0.0000f, 0.0000f };
	m_InputHUDIconDesc.vUVScale  = { 0.3078f, 0.1539f };

	fopen_s(&fp, "../Bin/Data/HUD_Icon_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputHUDIconDesc, sizeof(CHUD_Icon::HUD_ICON_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Icon"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputHUDIconDesc, &pObj)))
		return E_FAIL;

	m_pHUDIconObject = dynamic_pointer_cast<CHUD_Icon>(pObj);

	m_InputHUDInteractDesc.fSizeX = 300.f;
	m_InputHUDInteractDesc.fSizeY = 50.f;
	m_InputHUDInteractDesc.fX = 640.f;
	m_InputHUDInteractDesc.fY = 550.f;
	m_InputHUDInteractDesc.vUVOffset = { 0.3969f, 0.5938f };
	m_InputHUDInteractDesc.vUVScale  = { 0.6031f, 0.1047f };

	fopen_s(&fp, "../Bin/Data/HUD_Interact_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputHUDInteractDesc, sizeof(CHUD_Interact::HUD_INTERACT_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Interact"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputHUDInteractDesc, &pObj)))
		return E_FAIL;

	m_pHUDInteractObject = dynamic_pointer_cast<CHUD_Interact>(pObj);

	if (m_pHUDInteractObject)
		m_pHUDInteractObject->Set_Text(TEXT("상호작용"));

	m_InputHUDGainDesc.fSizeX = 320.f;
	m_InputHUDGainDesc.fSizeY = 70.f;
	m_InputHUDGainDesc.fX = 640.f;
	m_InputHUDGainDesc.fY = 120.f;
	m_InputHUDGainDesc.vUVOffset = { 0.3969f, 0.5938f };
	m_InputHUDGainDesc.vUVScale  = { 0.6031f, 0.1047f };
	m_InputHUDGainDesc.fIconX = 516.f;
	m_InputHUDGainDesc.fIconY = 120.f;
	m_InputHUDGainDesc.fIconSize = 48.f;
	m_InputHUDGainDesc.fNameX = 548.f;
	m_InputHUDGainDesc.fNameY = 110.f;
	m_InputHUDGainDesc.fCountX = 548.f;
	m_InputHUDGainDesc.fCountY = 132.f;

	fopen_s(&fp, "../Bin/Data/HUD_Gain_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputHUDGainDesc, sizeof(CHUD_Gain::HUD_GAIN_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gain"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputHUDGainDesc, &pObj)))
		return E_FAIL;

	m_pHUDGainObject = dynamic_pointer_cast<CHUD_Gain>(pObj);

	if (m_pHUDGainObject)
		m_pHUDGainObject->Show(ITEM_ID::ESTUS_FLASK, 3);

	m_InputHUDTitleDesc.fSizeX = 500.f;
	m_InputHUDTitleDesc.fSizeY = 120.f;
	m_InputHUDTitleDesc.fX = 640.f;
	m_InputHUDTitleDesc.fY = 250.f;
	m_InputHUDTitleDesc.vUVOffset = { 0.f, 0.f };
	m_InputHUDTitleDesc.vUVScale  = { 1.f, 1.f };

	fopen_s(&fp, "../Bin/Data/HUD_Title_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputHUDTitleDesc, sizeof(CHUD_Title::HUD_TITLE_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Title"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputHUDTitleDesc, &pObj)))
		return E_FAIL;

	m_pHUDTitleObject = dynamic_pointer_cast<CHUD_Title>(pObj);

	m_InputWeaponSlotIconDesc.fSizeX = 50.f;
	m_InputWeaponSlotIconDesc.fSizeY = 50.f;
	m_InputWeaponSlotIconDesc.fX = 380.f;
	m_InputWeaponSlotIconDesc.fY = 690.f;

	fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Weapon_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputWeaponSlotIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputWeaponSlotIconDesc, &pObj)))
		return E_FAIL;

	m_pWeaponSlotIconObject = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
	if (m_pWeaponSlotIconObject)
		m_pWeaponSlotIconObject->Set_Item(ITEM_ID::DRAKE_SWORD);

	m_InputShieldSlotIconDesc.fSizeX = 50.f;
	m_InputShieldSlotIconDesc.fSizeY = 50.f;
	m_InputShieldSlotIconDesc.fX = 190.f;
	m_InputShieldSlotIconDesc.fY = 690.f;

	fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Shield_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputShieldSlotIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputShieldSlotIconDesc, &pObj)))
		return E_FAIL;

	m_pShieldSlotIconObject = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
	if (m_pShieldSlotIconObject)
		m_pShieldSlotIconObject->Set_Item(ITEM_ID::SPIDER_SHIELD);

	m_InputPotionSlotIconDesc.fSizeX = 50.f;
	m_InputPotionSlotIconDesc.fSizeY = 50.f;
	m_InputPotionSlotIconDesc.fX = 285.f;
	m_InputPotionSlotIconDesc.fY = 750.f;

	fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Potion_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputPotionSlotIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputPotionSlotIconDesc, &pObj)))
		return E_FAIL;

	m_pPotionSlotIconObject = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
	if (m_pPotionSlotIconObject)
		m_pPotionSlotIconObject->Set_Item(ITEM_ID::ESTUS_FLASK);

	m_InputMenuDesc.fSizeX = 500.f;
	m_InputMenuDesc.fSizeY = 375.f;
	m_InputMenuDesc.fX = 640.f;
	m_InputMenuDesc.fY = 360.f;
	m_InputMenuDesc.vUVOffset = { 0.1437f, 0.4750f };
	m_InputMenuDesc.vUVScale  = { 0.3391f, 0.2531f };
	m_InputMenuDesc.fInvenIconX = 470.f;
	m_InputMenuDesc.fInvenIconY = 210.f;
	m_InputMenuDesc.fInvenIconSizeX = 60.f;
	m_InputMenuDesc.fInvenIconSizeY = 60.f;
	m_InputMenuDesc.fEquipIconX = 550.f;
	m_InputMenuDesc.fEquipIconY = 210.f;
	m_InputMenuDesc.fEquipIconSizeX = 60.f;
	m_InputMenuDesc.fEquipIconSizeY = 60.f;

	fopen_s(&fp, "../Bin/Data/HUD_Menu_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputMenuDesc, sizeof(CMenu::MENU_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Menu"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputMenuDesc, &pObj)))
		return E_FAIL;

	m_pMenuObject = dynamic_pointer_cast<CMenu>(pObj);

	m_InputMenuTooltipDesc.fSizeX = 1.f;
	m_InputMenuTooltipDesc.fSizeY = 1.f;
	m_InputMenuTooltipDesc.fX = 470.f;
	m_InputMenuTooltipDesc.fY = 270.f;
	m_InputMenuTooltipDesc.fScale = 0.6f;

	fopen_s(&fp, "../Bin/Data/HUD_MenuTooltip_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputMenuTooltipDesc, sizeof(CText::TEXT_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputMenuTooltipDesc, &pObj)))
		return E_FAIL;

	m_pMenuTooltipTextObject = dynamic_pointer_cast<CText>(pObj);
	if (m_pMenuObject)
		m_pMenuObject->Set_TooltipText(m_pMenuTooltipTextObject);

	/* Equip window frame: added before its contents so it renders behind them */
	m_InputEquipWindowDesc.fX = 640.f;
	m_InputEquipWindowDesc.fY = 380.f;
	m_InputEquipWindowDesc.fSizeX = 380.f;
	m_InputEquipWindowDesc.fSizeY = 420.f;
	m_InputEquipWindowDesc.vUVOffset = { 0.4594f, 0.0000f };
	m_InputEquipWindowDesc.vUVScale  = { 0.5406f, 0.5953f };
	m_InputEquipWindowDesc.fIconX = 640.f;
	m_InputEquipWindowDesc.fIconY = 210.f;
	m_InputEquipWindowDesc.fIconSizeX = 60.f;
	m_InputEquipWindowDesc.fIconSizeY = 122.f;
	m_InputEquipWindowDesc.fWeaponTypeIconX = 560.f;
	m_InputEquipWindowDesc.fWeaponTypeIconY = 250.f;
	m_InputEquipWindowDesc.fWeaponTypeIconSizeX = 50.f;
	m_InputEquipWindowDesc.fWeaponTypeIconSizeY = 47.f;
	m_InputEquipWindowDesc.fShieldTypeIconX = 640.f;
	m_InputEquipWindowDesc.fShieldTypeIconY = 250.f;
	m_InputEquipWindowDesc.fShieldTypeIconSizeX = 48.f;
	m_InputEquipWindowDesc.fShieldTypeIconSizeY = 49.f;
	m_InputEquipWindowDesc.fArmorTypeIconX = 720.f;
	m_InputEquipWindowDesc.fArmorTypeIconY = 250.f;
	m_InputEquipWindowDesc.fArmorTypeIconSizeX = 48.f;
	m_InputEquipWindowDesc.fArmorTypeIconSizeY = 50.f;
	{
		constexpr f32_t fSlotIconPosX[CEquip_Window::SLOT_ICON_COUNT] = { 520.f, 640.f, 760.f, 520.f, 640.f, 760.f };
		constexpr f32_t fSlotIconPosY[CEquip_Window::SLOT_ICON_COUNT] = { 320.f, 320.f, 320.f, 410.f, 410.f, 410.f };

		for (uint32_t i = 0; i < CEquip_Window::SLOT_ICON_COUNT; ++i)
		{
			m_InputEquipWindowDesc.fSlotIconX[i] = fSlotIconPosX[i];
			m_InputEquipWindowDesc.fSlotIconY[i] = fSlotIconPosY[i];
			m_InputEquipWindowDesc.fSlotIconSizeX[i] = 60.f;
			m_InputEquipWindowDesc.fSlotIconSizeY[i] = 70.f;
		}

		constexpr f32_t fSelectionSlotPosX = 950.f;
		constexpr f32_t fSelectionSlotPosY[CEquip_Window::SELECTION_SLOT_COUNT] = { 280.f, 340.f, 400.f, 460.f };

		for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
		{
			m_InputEquipWindowDesc.fSelectionSlotX[i] = fSelectionSlotPosX;
			m_InputEquipWindowDesc.fSelectionSlotY[i] = fSelectionSlotPosY[i];
			m_InputEquipWindowDesc.fSelectionSlotSizeX[i] = 50.f;
			m_InputEquipWindowDesc.fSelectionSlotSizeY[i] = 60.f;
		}
	}

	fopen_s(&fp, "../Bin/Data/HUD_EquipWindow_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputEquipWindowDesc, sizeof(CEquip_Window::EQUIP_WINDOW_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Equip_Window"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputEquipWindowDesc, &pObj)))
		return E_FAIL;

	m_pEquipWindowObject = dynamic_pointer_cast<CEquip_Window>(pObj);
	if (m_pMenuObject)
		m_pMenuObject->Set_EquipWindowFrame(m_pEquipWindowObject);

	m_InputEquipTitleDesc.fSizeX = 1.f;
	m_InputEquipTitleDesc.fSizeY = 1.f;
	m_InputEquipTitleDesc.fX = 640.f;
	m_InputEquipTitleDesc.fY = 185.f;
	m_InputEquipTitleDesc.fScale = 0.6f;

	fopen_s(&fp, "../Bin/Data/HUD_EquipTitle_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputEquipTitleDesc, sizeof(CText::TEXT_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputEquipTitleDesc, &pObj)))
		return E_FAIL;

	m_pEquipTitleTextObject = dynamic_pointer_cast<CText>(pObj);
	if (m_pEquipTitleTextObject)
		m_pEquipTitleTextObject->Set_Text(TEXT("장비"));

	if (m_pEquipWindowObject)
		m_pEquipWindowObject->Set_TitleText(m_pEquipTitleTextObject);

	m_InputEquipTooltipDesc.fSizeX = 1.f;
	m_InputEquipTooltipDesc.fSizeY = 1.f;
	m_InputEquipTooltipDesc.fX = 640.f;
	m_InputEquipTooltipDesc.fY = 560.f;
	m_InputEquipTooltipDesc.fScale = 0.5f;

	fopen_s(&fp, "../Bin/Data/HUD_EquipTooltip_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputEquipTooltipDesc, sizeof(CText::TEXT_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputEquipTooltipDesc, &pObj)))
		return E_FAIL;

	m_pEquipTooltipTextObject = dynamic_pointer_cast<CText>(pObj);
	if (m_pEquipTooltipTextObject)
		m_pEquipTooltipTextObject->Set_Text(TEXT("장비할 아이템을 선택하십시오"));

	if (m_pEquipWindowObject)
		m_pEquipWindowObject->Set_TooltipText(m_pEquipTooltipTextObject);

	/* Equip window slot 0/1: reflects the player's currently equipped weapon / shield (Tool preview only, no player) */
	m_InputEquipWeaponIconDesc.fSizeX = 50.f;
	m_InputEquipWeaponIconDesc.fSizeY = 50.f;
	m_InputEquipWeaponIconDesc.fX = 520.f;
	m_InputEquipWeaponIconDesc.fY = 320.f;

	fopen_s(&fp, "../Bin/Data/HUD_EquipWeaponIcon_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputEquipWeaponIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputEquipWeaponIconDesc, &pObj)))
		return E_FAIL;

	m_pEquipWeaponIconObject = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
	if (m_pEquipWeaponIconObject)
		m_pEquipWeaponIconObject->Set_Item(ITEM_ID::DRAKE_SWORD);

	if (m_pEquipWindowObject)
		m_pEquipWindowObject->Set_SlotItemIcon(0, m_pEquipWeaponIconObject);

	m_InputEquipShieldIconDesc.fSizeX = 50.f;
	m_InputEquipShieldIconDesc.fSizeY = 50.f;
	m_InputEquipShieldIconDesc.fX = 640.f;
	m_InputEquipShieldIconDesc.fY = 320.f;

	fopen_s(&fp, "../Bin/Data/HUD_EquipShieldIcon_Placements.dat", "rb");
	if (fp)
	{
		fread(&m_InputEquipShieldIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::TOOL), strLayerTag, &m_InputEquipShieldIconDesc, &pObj)))
		return E_FAIL;

	m_pEquipShieldIconObject = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
	if (m_pEquipShieldIconObject)
		m_pEquipShieldIconObject->Set_Item(ITEM_ID::SPIDER_SHIELD);

	if (m_pEquipWindowObject)
		m_pEquipWindowObject->Set_SlotItemIcon(1, m_pEquipShieldIconObject);

	/* Elite Knight armor icons: one per equip window slot 2-5, in HD / BD / AM / LG order */
	{
		constexpr ITEM_ID eArmorItems[4] = { ITEM_ID::ELITE_KNIGHT_HEAD, ITEM_ID::ELITE_KNIGHT_BODY, ITEM_ID::ELITE_KNIGHT_ARM, ITEM_ID::ELITE_KNIGHT_LEG };
		constexpr f32_t fArmorSlotX[4] = { 760.f, 520.f, 640.f, 760.f };
		constexpr f32_t fArmorSlotY[4] = { 320.f, 410.f, 410.f, 410.f };

		for (uint32_t i = 0; i < 4; ++i)
		{
			m_InputArmorIconDesc[i].fSizeX = 50.f;
			m_InputArmorIconDesc[i].fSizeY = 50.f;
			m_InputArmorIconDesc[i].fX = fArmorSlotX[i];
			m_InputArmorIconDesc[i].fY = fArmorSlotY[i];
		}

		fopen_s(&fp, "../Bin/Data/HUD_EquipArmorIcon_Placements.dat", "rb");
		if (fp)
		{
			fread(m_InputArmorIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 4, fp);
			fclose(fp);
		}

		for (uint32_t i = 0; i < 4; ++i)
		{
			pObj = nullptr;
			if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
				ETOUI(LEVEL::TOOL), strLayerTag, &m_InputArmorIconDesc[i], &pObj)))
				return E_FAIL;

			m_pArmorIconObjects[i] = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
			if (m_pArmorIconObjects[i])
				m_pArmorIconObjects[i]->Set_Item(eArmorItems[i]);

			if (m_pEquipWindowObject)
				m_pEquipWindowObject->Set_SlotItemIcon(2 + i, m_pArmorIconObjects[i]);
		}
	}

	/* Weapon/shield selection list placement preview */
	{
		constexpr f32_t fSelectionIconX = 950.f;
		constexpr f32_t fSelectionTextX = 985.f;
		constexpr f32_t fSelectionY[CEquip_Window::SELECTION_SLOT_COUNT] = { 280.f, 340.f, 400.f, 460.f };

		for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
		{
			m_InputEquipSelectionIconDesc[i].fSizeX = 40.f;
			m_InputEquipSelectionIconDesc[i].fSizeY = 40.f;
			m_InputEquipSelectionIconDesc[i].fX = fSelectionIconX;
			m_InputEquipSelectionIconDesc[i].fY = fSelectionY[i];
		}

		fopen_s(&fp, "../Bin/Data/HUD_EquipSelectionIcon_Placements.dat", "rb");
		if (fp)
		{
			fread(m_InputEquipSelectionIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), CEquip_Window::SELECTION_SLOT_COUNT, fp);
			fclose(fp);
		}

		for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
		{
			m_InputEquipSelectionTextDesc[i].fX = fSelectionTextX;
			m_InputEquipSelectionTextDesc[i].fY = fSelectionY[i];
			m_InputEquipSelectionTextDesc[i].fScale = 0.5f;
		}

		fopen_s(&fp, "../Bin/Data/HUD_EquipSelectionText_Placements.dat", "rb");
		if (fp)
		{
			fread(m_InputEquipSelectionTextDesc, sizeof(CText::TEXT_DESC), CEquip_Window::SELECTION_SLOT_COUNT, fp);
			fclose(fp);
		}

		for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
		{
			pObj = nullptr;
			if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
				ETOUI(LEVEL::TOOL), strLayerTag, &m_InputEquipSelectionIconDesc[i], &pObj)))
				return E_FAIL;

			m_pEquipSelectionIconObjects[i] = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
			if (m_pEquipWindowObject)
				m_pEquipWindowObject->Set_SelectionSlotIcon(i, m_pEquipSelectionIconObjects[i]);

			pObj = nullptr;
			if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
				ETOUI(LEVEL::TOOL), strLayerTag, &m_InputEquipSelectionTextDesc[i], &pObj)))
				return E_FAIL;

			m_pEquipSelectionTextObjects[i] = dynamic_pointer_cast<CText>(pObj);
			if (m_pEquipWindowObject)
				m_pEquipWindowObject->Set_SelectionSlotText(i, m_pEquipSelectionTextObjects[i]);
		}

		/* 배치 확인용 미리보기 — 실제 게임에선 Player가 인벤토리 기준으로 채움 */
		if (m_pEquipWindowObject)
			m_pEquipWindowObject->Show_Selection({ ITEM_ID::STRAIGHT_SWORD_HILT, ITEM_ID::DRAKE_SWORD, ITEM_ID::SPIDER_SHIELD }, nullptr);
	}

	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_Object(const wstring_t& strLayerTag)
{
	FILE* fp = nullptr;
	fopen_s(&fp, "../Bin/Data/Breakable_Floor_Placements.dat", "rb");
	if (!fp)
		return S_OK;

	uint32_t iCount = 0;
	fread(&iCount, sizeof(uint32_t), 1, fp);

	for (uint32_t i = 0; i < iCount; ++i)
	{
		CBreakable_Floor::BREAKABLEFLOOR_DESC desc{};
		fread(&desc, sizeof(CBreakable_Floor::BREAKABLEFLOOR_DESC), 1, fp);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Floor"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp);
			return E_FAIL;
		}

		m_PlacedBreakableFloor.push_back(desc);
		m_PlacedBreakableFloorObjects.push_back(dynamic_pointer_cast<CBreakable_Floor>(pObj));
	}

	fclose(fp);

	FILE* fp2 = nullptr;
	fopen_s(&fp2, "../Bin/Data/Breakable_Wall_Placements.dat", "rb");
	if (!fp2)
		return S_OK;

	uint32_t iWallCount = 0;
	fread(&iWallCount, sizeof(uint32_t), 1, fp2);

	for (uint32_t i = 0; i < iWallCount; ++i)
	{
		CBreakable_Wall::BREAKABLEWALL_DESC desc{};
		fread(&desc, sizeof(CBreakable_Wall::BREAKABLEWALL_DESC), 1, fp2);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Wall"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp2);
			return E_FAIL;
		}

		m_PlacedBreakableWall.push_back(desc);
		m_PlacedBreakableWallObjects.push_back(dynamic_pointer_cast<CBreakable_Wall>(pObj));
	}

	fclose(fp2);

	FILE* fp2_1 = nullptr;
	fopen_s(&fp2_1, "../Bin/Data/Breakable_Balcony_Placements.dat", "rb");
	if (!fp2_1)
		return S_OK;

	uint32_t iBalconyCount = 0;
	fread(&iBalconyCount, sizeof(uint32_t), 1, fp2_1);

	for (uint32_t i = 0; i < iBalconyCount; ++i)
	{
		CBreakable_Balcony::BREAKABLEBALCONY_DESC desc{};
		fread(&desc, sizeof(CBreakable_Balcony::BREAKABLEBALCONY_DESC), 1, fp2_1);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Balcony"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp2_1);
			return E_FAIL;
		}

		m_PlacedBreakableBalcony.push_back(desc);
		m_PlacedBreakableBalconyObjects.push_back(dynamic_pointer_cast<CBreakable_Balcony>(pObj));
	}

	fclose(fp2_1);

	FILE* fp3 = nullptr;
	fopen_s(&fp3, "../Bin/Data/Bonfire_Placements.dat", "rb");
	if (!fp3)
		return S_OK;

	uint32_t iBonfireCount = 0;
	fread(&iBonfireCount, sizeof(uint32_t), 1, fp3);

	for (uint32_t i = 0; i < iBonfireCount; ++i)
	{
		CBonfire::BONFIRE_DESC desc{};
		fread(&desc, sizeof(CBonfire::BONFIRE_DESC), 1, fp3);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Bonfire"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp3);
			return E_FAIL;
		}

		m_PlacedBonfire.push_back(desc);
		m_PlacedBonfireObjects.push_back(dynamic_pointer_cast<CBonfire>(pObj));
	}

	fclose(fp3);

	FILE* fp4 = nullptr;
	fopen_s(&fp4, "../Bin/Data/Wrecking_Ball_Placements.dat", "rb");
	if (!fp4)
		return S_OK;

	uint32_t iWreckingBallCount = 0;
	fread(&iWreckingBallCount, sizeof(uint32_t), 1, fp4);

	for (uint32_t i = 0; i < iWreckingBallCount; ++i)
	{
		CWrecking_Ball::WRECKINGBALL_DESC desc{};
		fread(&desc, sizeof(CWrecking_Ball::WRECKINGBALL_DESC), 1, fp4);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Wrecking_Ball"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp4);
			return E_FAIL;
		}

		m_PlacedWreckingBall.push_back(desc);
		m_PlacedWreckingBallObjects.push_back(dynamic_pointer_cast<CWrecking_Ball>(pObj));
	}

	fclose(fp4);

	FILE* fp5 = nullptr;
	fopen_s(&fp5, "../Bin/Data/Ladder_Placements.dat", "rb");
	if (!fp5)
		return S_OK;

	uint32_t iLadderCount = 0;
	fread(&iLadderCount, sizeof(uint32_t), 1, fp5);

	for (uint32_t i = 0; i < iLadderCount; ++i)
	{
		CLadder::LADDER_DESC desc{};
		fread(&desc, sizeof(CLadder::LADDER_DESC), 1, fp5);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Ladder"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp5);
			return E_FAIL;
		}

		m_PlacedLadder.push_back(desc);
		m_PlacedLadderObjects.push_back(dynamic_pointer_cast<CLadder>(pObj));
	}

	fclose(fp5);

	FILE* fp6 = nullptr;
	fopen_s(&fp6, "../Bin/Data/Cell_Gate_Placements.dat", "rb");
	if (!fp6)
		return S_OK;

	uint32_t iCellGateCount = 0;
	fread(&iCellGateCount, sizeof(uint32_t), 1, fp6);

	for (uint32_t i = 0; i < iCellGateCount; ++i)
	{
		CCell_Gate::CELLGATE_DESC desc{};
		fread(&desc, sizeof(CCell_Gate::CELLGATE_DESC), 1, fp6);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Cell_Gate"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp6);
			return E_FAIL;
		}

		m_PlacedCellGate.push_back(desc);
		m_PlacedCellGateObjects.push_back(dynamic_pointer_cast<CCell_Gate>(pObj));
	}

	fclose(fp6);

	FILE* fp7 = nullptr;
	fopen_s(&fp7, "../Bin/Data/Big_Gate_Placements.dat", "rb");
	if (!fp7)
		return S_OK;

	uint32_t iBigGateCount = 0;
	fread(&iBigGateCount, sizeof(uint32_t), 1, fp7);

	for (uint32_t i = 0; i < iBigGateCount; ++i)
	{
		CBig_Gate::BIGGATE_DESC desc{};
		fread(&desc, sizeof(CBig_Gate::BIGGATE_DESC), 1, fp7);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Big_Gate"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp7);
			return E_FAIL;
		}

		m_PlacedBigGate.push_back(desc);
		m_PlacedBigGateObjects.push_back(dynamic_pointer_cast<CBig_Gate>(pObj));
	}

	fclose(fp7);

	FILE* fp8 = nullptr;
	fopen_s(&fp8, "../Bin/Data/Shutter_Gate_Placements.dat", "rb");
	if (!fp8)
		return S_OK;

	uint32_t iShutterGateCount = 0;
	fread(&iShutterGateCount, sizeof(uint32_t), 1, fp8);

	for (uint32_t i = 0; i < iShutterGateCount; ++i)
	{
		CShutter_Gate::SHUTTERGATE_DESC desc{};
		fread(&desc, sizeof(CShutter_Gate::SHUTTERGATE_DESC), 1, fp8);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Shutter_Gate"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp8);
			return E_FAIL;
		}

		m_PlacedShutterGate.push_back(desc);
		m_PlacedShutterGateObjects.push_back(dynamic_pointer_cast<CShutter_Gate>(pObj));
	}

	fclose(fp8);

	FILE* fp8_1 = nullptr;
	fopen_s(&fp8_1, "../Bin/Data/Stone_Gate_Placements.dat", "rb");
	if (!fp8_1)
		return S_OK;

	uint32_t iStoneGateCount = 0;
	fread(&iStoneGateCount, sizeof(uint32_t), 1, fp8_1);

	for (uint32_t i = 0; i < iStoneGateCount; ++i)
	{
		CStone_Gate::STONEGATE_DESC desc{};
		fread(&desc, sizeof(CStone_Gate::STONEGATE_DESC), 1, fp8_1);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Stone_Gate"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp8_1);
			return E_FAIL;
		}

		m_PlacedStoneGate.push_back(desc);
		m_PlacedStoneGateObjects.push_back(dynamic_pointer_cast<CStone_Gate>(pObj));
	}

	fclose(fp8_1);

	FILE* fp9 = nullptr;
	fopen_s(&fp9, "../Bin/Data/Elite_Knight_Placements.dat", "rb");
	if (!fp9)
		return S_OK;

	uint32_t iEliteKnightCount = 0;
	fread(&iEliteKnightCount, sizeof(uint32_t), 1, fp9);

	for (uint32_t i = 0; i < iEliteKnightCount; ++i)
	{
		CElite_Knight::ELITEKNIGHT_DESC desc{};
		fread(&desc, sizeof(CElite_Knight::ELITEKNIGHT_DESC), 1, fp9);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Elite_Knight"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp9);
			return E_FAIL;
		}

		m_PlacedEliteKnight.push_back(desc);
		m_PlacedEliteKnightObjects.push_back(dynamic_pointer_cast<CElite_Knight>(pObj));
	}

	fclose(fp9);

	FILE* fp10 = nullptr;
	fopen_s(&fp10, "../Bin/Data/Item_Placements.dat", "rb");
	if (!fp10)
		return S_OK;

	uint32_t iItemCount = 0;
	fread(&iItemCount, sizeof(uint32_t), 1, fp10);

	for (uint32_t i = 0; i < iItemCount; ++i)
	{
		CItem::ITEM_DESC desc{};
		fread(&desc, sizeof(CItem::ITEM_DESC), 1, fp10);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Item"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp10);
			return E_FAIL;
		}

		m_PlacedItem.push_back(desc);
		m_PlacedItemObjects.push_back(dynamic_pointer_cast<CItem>(pObj));
	}

	fclose(fp10);

	FILE* fp11 = nullptr;
	fopen_s(&fp11, "../Bin/Data/Torch_Placements.dat", "rb");
	if (!fp11)
		return S_OK;

	uint32_t iTorchCount = 0;
	fread(&iTorchCount, sizeof(uint32_t), 1, fp11);

	for (uint32_t i = 0; i < iTorchCount; ++i)
	{
		CTorch::TORCH_DESC desc{};
		fread(&desc, sizeof(CTorch::TORCH_DESC), 1, fp11);

		shared_ptr<CGameObject> pObj{};
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Torch"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp11);
			return E_FAIL;
		}

		m_PlacedTorch.push_back(desc);
		m_PlacedTorchObjects.push_back(dynamic_pointer_cast<CTorch>(pObj));
	}

	fclose(fp11);

	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_Monster(const wstring_t& strLayerTag)
{
	FILE* fp = nullptr;
	fopen_s(&fp, "../Bin/Data/Hollow_Placements.dat", "rb");
	if (!fp)
		return S_OK;

	uint32_t iCount = 0;
	fread(&iCount, sizeof(uint32_t), 1, fp);

	for (uint32_t i = 0; i < iCount; ++i)
	{
		CHollow::HOLLOW_DESC desc{};
		fread(&desc, sizeof(CHollow::HOLLOW_DESC), 1, fp);

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Hollow"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp);
			return E_FAIL;
		}

		m_PlacedHollows.push_back(desc);
		m_PlacedHollowObjects.push_back(dynamic_pointer_cast<CHollow>(pObj));
	}

	fclose(fp);
	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_Boss(const wstring_t& strLayerTag)
{
	FILE* fp = nullptr;
	fopen_s(&fp, "../Bin/Data/Asylum_Demon_Placements.dat", "rb");
	if (!fp)
		return S_OK;

	uint32_t iCount = 0;
	fread(&iCount, sizeof(uint32_t), 1, fp);

	for (uint32_t i = 0; i < iCount; ++i)
	{
		CAsylum_Demon::ASYLUMDEMON_DESC desc{};
		fread(&desc, sizeof(CAsylum_Demon::ASYLUMDEMON_DESC), 1, fp);

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Asylum_Demon"),
			ETOUI(LEVEL::TOOL), strLayerTag, &desc, &pObj)))
		{
			fclose(fp);
			return E_FAIL;
		}

		m_PlacedAsylumDemons.push_back(desc);
		m_PlacedAsylumDemonObjects.push_back(dynamic_pointer_cast<CAsylum_Demon>(pObj));
	}

	fclose(fp);
	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_UI(const wstring_t& strLayerTag)
{
	CButton::BUTTON_DESC Desc{};

	Desc.fSizeX = 300.f;
	Desc.fSizeY = 50.f;
	Desc.fX = 640.f;
	Desc.fY = 550.f;

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::TOOL), TEXT("Prototype_GameObject_Button"),
		ETOUI(LEVEL::TOOL), strLayerTag, &Desc)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CLevel_Tool> CLevel_Tool::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CLevel_Tool>(new CLevel_Tool(pDevice, pContext));

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created: CLevel_Tool");
		return nullptr;
	}

	return pInstance;
}

void CLevel_Tool::Render_Panel_Spawn()
{
	ImGui::Begin("Spawn");

	if (ImGui::BeginTabBar("SpawnTabs"))
	{
		if (ImGui::BeginTabItem("Hollow"))
		{
			ImGui::DragFloat3("Position##new", &m_InputHollowDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputHollowDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new",    &m_InputHollowDesc.vScale.x,    0.01f, 0.01f, 100.f);

			const char* variantNames[] = { "NORMAL", "KNIFE", "CLUB", "BOW" };
			int32_t iVariant = static_cast<int32_t>(m_InputHollowDesc.eVariant);
			if (ImGui::Combo("Variant##new", &iVariant, variantNames, 4))
				m_InputHollowDesc.eVariant = static_cast<CHollow::VARIANT>(iVariant);

			if (m_InputHollowDesc.eVariant == CHollow::VARIANT::NORMAL)
			{
				const char* moanNames[] = { "MOAN_KNEEL", "MOAN_STAND" };
				int32_t iMoan = (m_InputHollowDesc.eMoanAnim == CHollow::HOLLOW_STATE::MOAN_STAND) ? 1 : 0;
				if (ImGui::Combo("Moan##new", &iMoan, moanNames, 2))
					m_InputHollowDesc.eMoanAnim = iMoan
						? CHollow::HOLLOW_STATE::MOAN_STAND
						: CHollow::HOLLOW_STATE::MOAN_KNEEL;
			}

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Hollow"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Monster"), &m_InputHollowDesc, &pObj);

				if (pObj)
				{
					m_PlacedHollows.push_back(m_InputHollowDesc);
					m_PlacedHollowObjects.push_back(dynamic_pointer_cast<CHollow>(pObj));
					m_iSelectedHollow = static_cast<int32_t>(m_PlacedHollows.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedHollows.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedHollows.size()); ++i)
			{
				const auto& p = m_PlacedHollows[i];
				char label[64];
				sprintf_s(label, "[%d] %s (%.1f, %.1f, %.1f)", i,
					variantNames[static_cast<int32_t>(p.eVariant)],
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedHollow == i))
					m_iSelectedHollow = i;
			}

			if (m_iSelectedHollow >= 0 && m_iSelectedHollow < static_cast<int32_t>(m_PlacedHollows.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc    = m_PlacedHollows[m_iSelectedHollow];
				auto  pHollow = m_PlacedHollowObjects[m_iSelectedHollow];
				bool  bDirty  = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit",    &desc.vScale.x,    0.01f, 0.01f, 100.f);

				if (bDirty && pHollow)
					Apply_Transform(pHollow, desc);

				if (pHollow)
				{
					ImGui::Separator();
					ImGui::Text("== Animation ==");

					uint32_t iNumAnims = pHollow->Get_NumAnimations();
					int32_t  iCurAnim  = static_cast<int32_t>(pHollow->Get_CurrentAnimIndex());

					if (ImGui::BeginCombo("Animation##edit",
						iNumAnims > 0 ? pHollow->Get_AnimationName(iCurAnim) : "None"))
					{
						for (uint32_t i = 0; i < iNumAnims; ++i)
						{
							bool bSelected = (iCurAnim == static_cast<int32_t>(i));
							if (ImGui::Selectable(pHollow->Get_AnimationName(i), bSelected))
								pHollow->Set_AnimationIndex(i);

							if (bSelected)
								ImGui::SetItemDefaultFocus();
						}

						ImGui::EndCombo();
					}
				}

				ImGui::Separator();
				if (ImGui::Button("Delete##Hollow"))
				{
					if (pHollow)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Monster"), pHollow);

					m_PlacedHollows.erase(m_PlacedHollows.begin() + m_iSelectedHollow);
					m_PlacedHollowObjects.erase(m_PlacedHollowObjects.begin() + m_iSelectedHollow);
					m_iSelectedHollow = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Hollow"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Hollow_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedHollows.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedHollows.data(), sizeof(CHollow::HOLLOW_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Asylum Demon"))
		{
			ImGui::DragFloat3("Position##new", &m_InputAsylumDemonDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputAsylumDemonDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new",    &m_InputAsylumDemonDesc.vScale.x,    0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Asylum_Demon"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Boss"), &m_InputAsylumDemonDesc, &pObj);

				if (pObj)
				{
					m_PlacedAsylumDemons.push_back(m_InputAsylumDemonDesc);
					m_PlacedAsylumDemonObjects.push_back(dynamic_pointer_cast<CAsylum_Demon>(pObj));
					m_iSelectedAsylumDemon = static_cast<int32_t>(m_PlacedAsylumDemons.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedAsylumDemons.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedAsylumDemons.size()); ++i)
			{
				const auto& p = m_PlacedAsylumDemons[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedAsylumDemon == i))
					m_iSelectedAsylumDemon = i;
			}

			if (m_iSelectedAsylumDemon >= 0 && m_iSelectedAsylumDemon < static_cast<int32_t>(m_PlacedAsylumDemons.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc         = m_PlacedAsylumDemons[m_iSelectedAsylumDemon];
				auto  pAsylumDemon  = m_PlacedAsylumDemonObjects[m_iSelectedAsylumDemon];
				bool  bDirty       = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit",    &desc.vScale.x,    0.01f, 0.01f, 100.f);

				if (bDirty && pAsylumDemon)
					Apply_Transform(pAsylumDemon, desc);

				if (pAsylumDemon)
				{
					ImGui::Separator();
					ImGui::Text("== Animation ==");

					uint32_t iNumAnims = pAsylumDemon->Get_NumAnimations();
					int32_t  iCurAnim  = static_cast<int32_t>(pAsylumDemon->Get_CurrentAnimIndex());

					if (ImGui::BeginCombo("Animation##edit",
						iNumAnims > 0 ? pAsylumDemon->Get_AnimationName(iCurAnim) : "None"))
					{
						for (uint32_t i = 0; i < iNumAnims; ++i)
						{
							bool bSelected = (iCurAnim == static_cast<int32_t>(i));
							if (ImGui::Selectable(pAsylumDemon->Get_AnimationName(i), bSelected))
								pAsylumDemon->Set_AnimationIndex(i);

							if (bSelected)
								ImGui::SetItemDefaultFocus();
						}

						ImGui::EndCombo();
					}
				}

				ImGui::Separator();
				if (ImGui::Button("Delete##AsylumDemon"))
				{
					if (pAsylumDemon)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Boss"), pAsylumDemon);

					m_PlacedAsylumDemons.erase(m_PlacedAsylumDemons.begin() + m_iSelectedAsylumDemon);
					m_PlacedAsylumDemonObjects.erase(m_PlacedAsylumDemonObjects.begin() + m_iSelectedAsylumDemon);
					m_iSelectedAsylumDemon = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##AsylumDemon"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Asylum_Demon_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedAsylumDemons.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedAsylumDemons.data(), sizeof(CAsylum_Demon::ASYLUMDEMON_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Breakable Floor"))
			{
				ImGui::DragFloat3("Position##new", &m_InputBreakableFloorDesc.vPosition.x, 0.1f);
				ImGui::SliderFloat("Rotation##new", &m_InputBreakableFloorDesc.fRotation, 0.f, 359.f);
				ImGui::DragFloat3("Scale##new", &m_InputBreakableFloorDesc.vScale.x, 0.01f, 0.01f, 100.f);

				if (ImGui::Button("Add"))
				{
					shared_ptr<CGameObject> pObj;
					CGameInstance::Get().Add_GameObject_to_Layer(
						ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Floor"),
						ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputBreakableFloorDesc, &pObj);

					if (pObj)
					{
						m_PlacedBreakableFloor.push_back(m_InputBreakableFloorDesc);
						m_PlacedBreakableFloorObjects.push_back(dynamic_pointer_cast<CBreakable_Floor>(pObj));
						m_iSelectedBreakableFloor = static_cast<int32_t>(m_PlacedBreakableFloor.size()) - 1;
					}
				}

				ImGui::Separator();
				ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedBreakableFloor.size()));

				for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedBreakableFloor.size()); ++i)
				{
					const auto& p = m_PlacedBreakableFloor[i];
					char label[64];
					sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
						p.vPosition.x, p.vPosition.y, p.vPosition.z);

					if (ImGui::Selectable(label, m_iSelectedBreakableFloor == i))
						m_iSelectedBreakableFloor = i;
				}

				if (m_iSelectedBreakableFloor >= 0 && m_iSelectedBreakableFloor < static_cast<int32_t>(m_PlacedBreakableFloor.size()))
				{
					ImGui::Separator();
					ImGui::Text("== Transform ==");

					auto& desc = m_PlacedBreakableFloor[m_iSelectedBreakableFloor];
					auto  pBreakableFloor = m_PlacedBreakableFloorObjects[m_iSelectedBreakableFloor];
					bool  bDirty = false;

					bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
					bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
					bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

					if (bDirty && pBreakableFloor)
						Apply_Transform(pBreakableFloor, desc);

					ImGui::Separator();
					if (ImGui::Button("Delete##BreakableFllor"))
					{
						if (pBreakableFloor)
							CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pBreakableFloor);

						m_PlacedBreakableFloor.erase(m_PlacedBreakableFloor.begin() + m_iSelectedBreakableFloor);
						m_PlacedBreakableFloorObjects.erase(m_PlacedBreakableFloorObjects.begin() + m_iSelectedBreakableFloor);
						m_iSelectedBreakableFloor = -1;
					}
				}

				ImGui::Separator();
				if (ImGui::Button("Save##BreakableFloor"))
				{
					CreateDirectoryA("../Bin/Data", nullptr);

					FILE* fp = nullptr;
					fopen_s(&fp, "../Bin/Data/Breakable_Floor_Placements.dat", "wb");
					if (fp)
					{
						uint32_t iCount = static_cast<uint32_t>(m_PlacedBreakableFloor.size());
						fwrite(&iCount, sizeof(uint32_t), 1, fp);
						fwrite(m_PlacedBreakableFloor.data(), sizeof(CBreakable_Floor::BREAKABLEFLOOR_DESC), iCount, fp);
						fclose(fp);
					}
				}

				ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Breakable Wall"))
		{
			ImGui::DragFloat3("Position##new", &m_InputBreakableWallDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputBreakableWallDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputBreakableWallDesc.vScale.x, 0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Wall"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputBreakableWallDesc, &pObj);

				if (pObj)
				{
					m_PlacedBreakableWall.push_back(m_InputBreakableWallDesc);
					m_PlacedBreakableWallObjects.push_back(dynamic_pointer_cast<CBreakable_Wall>(pObj));
					m_iSelectedBreakableWall = static_cast<int32_t>(m_PlacedBreakableWall.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedBreakableWall.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedBreakableWall.size()); ++i)
			{
				const auto& p = m_PlacedBreakableWall[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedBreakableWall == i))
					m_iSelectedBreakableWall = i;
			}

			if (m_iSelectedBreakableWall >= 0 && m_iSelectedBreakableWall < static_cast<int32_t>(m_PlacedBreakableWall.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc       = m_PlacedBreakableWall[m_iSelectedBreakableWall];
				auto  pWall      = m_PlacedBreakableWallObjects[m_iSelectedBreakableWall];
				bool  bDirty     = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pWall)
					Apply_Transform(pWall, desc);

				ImGui::Separator();
				if (ImGui::Button("Delete##BreakableWall"))
				{
					if (pWall)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pWall);

					m_PlacedBreakableWall.erase(m_PlacedBreakableWall.begin() + m_iSelectedBreakableWall);
					m_PlacedBreakableWallObjects.erase(m_PlacedBreakableWallObjects.begin() + m_iSelectedBreakableWall);
					m_iSelectedBreakableWall = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##BreakableWall"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Breakable_Wall_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedBreakableWall.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedBreakableWall.data(), sizeof(CBreakable_Wall::BREAKABLEWALL_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Breakable Balcony"))
		{
			ImGui::DragFloat3("Position##new", &m_InputBreakableBalconyDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputBreakableBalconyDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputBreakableBalconyDesc.vScale.x, 0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Balcony"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputBreakableBalconyDesc, &pObj);

				if (pObj)
				{
					m_PlacedBreakableBalcony.push_back(m_InputBreakableBalconyDesc);
					m_PlacedBreakableBalconyObjects.push_back(dynamic_pointer_cast<CBreakable_Balcony>(pObj));
					m_iSelectedBreakableBalcony = static_cast<int32_t>(m_PlacedBreakableBalcony.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedBreakableBalcony.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedBreakableBalcony.size()); ++i)
			{
				const auto& p = m_PlacedBreakableBalcony[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedBreakableBalcony == i))
					m_iSelectedBreakableBalcony = i;
			}

			if (m_iSelectedBreakableBalcony >= 0 && m_iSelectedBreakableBalcony < static_cast<int32_t>(m_PlacedBreakableBalcony.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc      = m_PlacedBreakableBalcony[m_iSelectedBreakableBalcony];
				auto  pBalcony  = m_PlacedBreakableBalconyObjects[m_iSelectedBreakableBalcony];
				bool  bDirty    = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pBalcony)
					Apply_Transform(pBalcony, desc);

				ImGui::Separator();
				if (ImGui::Button("Delete##BreakableBalcony"))
				{
					if (pBalcony)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pBalcony);

					m_PlacedBreakableBalcony.erase(m_PlacedBreakableBalcony.begin() + m_iSelectedBreakableBalcony);
					m_PlacedBreakableBalconyObjects.erase(m_PlacedBreakableBalconyObjects.begin() + m_iSelectedBreakableBalcony);
					m_iSelectedBreakableBalcony = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##BreakableBalcony"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Breakable_Balcony_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedBreakableBalcony.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedBreakableBalcony.data(), sizeof(CBreakable_Balcony::BREAKABLEBALCONY_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Bonfire"))
		{
			ImGui::DragFloat3("Position##new", &m_InputBonfireDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputBonfireDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputBonfireDesc.vScale.x, 0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Bonfire"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputBonfireDesc, &pObj);

				if (pObj)
				{
					m_PlacedBonfire.push_back(m_InputBonfireDesc);
					m_PlacedBonfireObjects.push_back(dynamic_pointer_cast<CBonfire>(pObj));
					m_iSelectedBonfire = static_cast<int32_t>(m_PlacedBonfire.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedBonfire.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedBonfire.size()); ++i)
			{
				const auto& p = m_PlacedBonfire[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedBonfire == i))
					m_iSelectedBonfire = i;
			}

			if (m_iSelectedBonfire >= 0 && m_iSelectedBonfire < static_cast<int32_t>(m_PlacedBonfire.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc     = m_PlacedBonfire[m_iSelectedBonfire];
				auto  pBonfire = m_PlacedBonfireObjects[m_iSelectedBonfire];
				bool  bDirty   = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pBonfire)
					Apply_Transform(pBonfire, desc);

				ImGui::Separator();
				if (ImGui::Button("Delete##Bonfire"))
				{
					if (pBonfire)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pBonfire);

					m_PlacedBonfire.erase(m_PlacedBonfire.begin() + m_iSelectedBonfire);
					m_PlacedBonfireObjects.erase(m_PlacedBonfireObjects.begin() + m_iSelectedBonfire);
					m_iSelectedBonfire = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Bonfire"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Bonfire_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedBonfire.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedBonfire.data(), sizeof(CBonfire::BONFIRE_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Torch"))
		{
			ImGui::DragFloat3("Position##new", &m_InputTorchDesc.vPosition.x, 0.1f);
			ImGui::DragFloat("Scale##new", &m_InputTorchDesc.fScale, 0.01f, 0.01f, 100.f);
			ImGui::ColorEdit4("Color##new", &m_InputTorchDesc.vColor.x);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Torch"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputTorchDesc, &pObj);

				if (pObj)
				{
					m_PlacedTorch.push_back(m_InputTorchDesc);
					m_PlacedTorchObjects.push_back(dynamic_pointer_cast<CTorch>(pObj));
					m_iSelectedTorch = static_cast<int32_t>(m_PlacedTorch.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedTorch.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedTorch.size()); ++i)
			{
				const auto& p = m_PlacedTorch[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedTorch == i))
					m_iSelectedTorch = i;
			}

			if (m_iSelectedTorch >= 0 && m_iSelectedTorch < static_cast<int32_t>(m_PlacedTorch.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc   = m_PlacedTorch[m_iSelectedTorch];
				auto  pTorch = m_PlacedTorchObjects[m_iSelectedTorch];
				bool  bDirty = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::ColorEdit4("Color##edit", &desc.vColor.x);
				/* Scale은 이펙트 생성 시점에만 반영됨 - 저장 후 재배치/재시작 시 적용 */
				ImGui::DragFloat("Scale##edit", &desc.fScale, 0.01f, 0.01f, 100.f);

				if (bDirty && pTorch)
					Apply_Transform(pTorch, desc);

				ImGui::Separator();
				if (ImGui::Button("Delete##Torch"))
				{
					if (pTorch)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pTorch);

					m_PlacedTorch.erase(m_PlacedTorch.begin() + m_iSelectedTorch);
					m_PlacedTorchObjects.erase(m_PlacedTorchObjects.begin() + m_iSelectedTorch);
					m_iSelectedTorch = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Torch"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Torch_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedTorch.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedTorch.data(), sizeof(CTorch::TORCH_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Wrecking Ball"))
		{
			ImGui::DragFloat3("Position##new", &m_InputWreckingBallDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputWreckingBallDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputWreckingBallDesc.vScale.x, 0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Wrecking_Ball"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputWreckingBallDesc, &pObj);

				if (pObj)
				{
					m_PlacedWreckingBall.push_back(m_InputWreckingBallDesc);
					m_PlacedWreckingBallObjects.push_back(dynamic_pointer_cast<CWrecking_Ball>(pObj));
					m_iSelectedWreckingBall = static_cast<int32_t>(m_PlacedWreckingBall.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedWreckingBall.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedWreckingBall.size()); ++i)
			{
				const auto& p = m_PlacedWreckingBall[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedWreckingBall == i))
					m_iSelectedWreckingBall = i;
			}

			if (m_iSelectedWreckingBall >= 0 && m_iSelectedWreckingBall < static_cast<int32_t>(m_PlacedWreckingBall.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc         = m_PlacedWreckingBall[m_iSelectedWreckingBall];
				auto  pWreckingBall = m_PlacedWreckingBallObjects[m_iSelectedWreckingBall];
				bool  bDirty       = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pWreckingBall)
					Apply_Transform(pWreckingBall, desc);

				if (pWreckingBall)
				{
					ImGui::Separator();
					ImGui::Text("== Animation ==");

					uint32_t iNumAnims = pWreckingBall->Get_NumAnimations();
					int32_t  iCurAnim  = static_cast<int32_t>(pWreckingBall->Get_CurrentAnimIndex());

					if (ImGui::BeginCombo("Animation##edit",
						iNumAnims > 0 ? pWreckingBall->Get_AnimationName(iCurAnim) : "None"))
					{
						for (uint32_t i = 0; i < iNumAnims; ++i)
						{
							bool bSelected = (iCurAnim == static_cast<int32_t>(i));
							if (ImGui::Selectable(pWreckingBall->Get_AnimationName(i), bSelected))
								pWreckingBall->Set_AnimationIndex(i);

							if (bSelected)
								ImGui::SetItemDefaultFocus();
						}

						ImGui::EndCombo();
					}
				}

				ImGui::Separator();
				if (ImGui::Button("Delete##WreckingBall"))
				{
					if (pWreckingBall)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pWreckingBall);

					m_PlacedWreckingBall.erase(m_PlacedWreckingBall.begin() + m_iSelectedWreckingBall);
					m_PlacedWreckingBallObjects.erase(m_PlacedWreckingBallObjects.begin() + m_iSelectedWreckingBall);
					m_iSelectedWreckingBall = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##WreckingBall"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Wrecking_Ball_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedWreckingBall.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedWreckingBall.data(), sizeof(CWrecking_Ball::WRECKINGBALL_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Ladder"))
		{
			ImGui::DragFloat3("Position##new", &m_InputLadderDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputLadderDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputLadderDesc.vScale.x, 0.01f, 0.01f, 100.f);
			ImGui::DragFloat("Height##new", &m_InputLadderDesc.fHeight, 0.1f, 0.1f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Ladder"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputLadderDesc, &pObj);

				if (pObj)
				{
					m_PlacedLadder.push_back(m_InputLadderDesc);
					m_PlacedLadderObjects.push_back(dynamic_pointer_cast<CLadder>(pObj));
					m_iSelectedLadder = static_cast<int32_t>(m_PlacedLadder.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedLadder.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedLadder.size()); ++i)
			{
				const auto& p = m_PlacedLadder[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedLadder == i))
					m_iSelectedLadder = i;
			}

			if (m_iSelectedLadder >= 0 && m_iSelectedLadder < static_cast<int32_t>(m_PlacedLadder.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc    = m_PlacedLadder[m_iSelectedLadder];
				auto  pLadder = m_PlacedLadderObjects[m_iSelectedLadder];
				bool  bDirty  = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pLadder)
					Apply_Transform(pLadder, desc);

				if (ImGui::DragFloat("Height##edit", &desc.fHeight, 0.1f, 0.1f, 100.f) && pLadder)
					pLadder->Set_Height(desc.fHeight);

				ImGui::Separator();
				if (ImGui::Button("Delete##Ladder"))
				{
					if (pLadder)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pLadder);

					m_PlacedLadder.erase(m_PlacedLadder.begin() + m_iSelectedLadder);
					m_PlacedLadderObjects.erase(m_PlacedLadderObjects.begin() + m_iSelectedLadder);
					m_iSelectedLadder = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Ladder"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Ladder_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedLadder.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedLadder.data(), sizeof(CLadder::LADDER_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Cell_Gate"))
		{
			ImGui::DragFloat3("Position##new", &m_InputCellGateDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputCellGateDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputCellGateDesc.vScale.x, 0.01f, 0.01f, 100.f);
			ImGui::Checkbox("Mirrored##new", &m_InputCellGateDesc.bMirrored);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Cell_Gate"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputCellGateDesc, &pObj);

				if (pObj)
				{
					m_PlacedCellGate.push_back(m_InputCellGateDesc);
					m_PlacedCellGateObjects.push_back(dynamic_pointer_cast<CCell_Gate>(pObj));
					m_iSelectedCellGate = static_cast<int32_t>(m_PlacedCellGate.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedCellGate.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedCellGate.size()); ++i)
			{
				const auto& p = m_PlacedCellGate[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedCellGate == i))
					m_iSelectedCellGate = i;
			}

			if (m_iSelectedCellGate >= 0 && m_iSelectedCellGate < static_cast<int32_t>(m_PlacedCellGate.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc      = m_PlacedCellGate[m_iSelectedCellGate];
				auto  pCellGate = m_PlacedCellGateObjects[m_iSelectedCellGate];
				bool  bDirty    = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pCellGate)
					Apply_Transform(pCellGate, desc);

				if (ImGui::Checkbox("Mirrored##edit", &desc.bMirrored) && pCellGate)
					pCellGate->Set_Mirrored(desc.bMirrored);

				if (pCellGate)
				{
					ImGui::Separator();
					ImGui::Text("== Animation ==");

					uint32_t iNumAnims = pCellGate->Get_NumAnimations();
					int32_t  iCurAnim  = static_cast<int32_t>(pCellGate->Get_CurrentAnimIndex());

					if (ImGui::BeginCombo("Animation##edit",
						iNumAnims > 0 ? pCellGate->Get_AnimationName(iCurAnim) : "None"))
					{
						for (uint32_t i = 0; i < iNumAnims; ++i)
						{
							bool bSelected = (iCurAnim == static_cast<int32_t>(i));
							if (ImGui::Selectable(pCellGate->Get_AnimationName(i), bSelected))
								pCellGate->Set_AnimationIndex(i);

							if (bSelected)
								ImGui::SetItemDefaultFocus();
						}

						ImGui::EndCombo();
					}
				}

				ImGui::Separator();
				if (ImGui::Button("Delete##Cell_Gate"))
				{
					if (pCellGate)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pCellGate);

					m_PlacedCellGate.erase(m_PlacedCellGate.begin() + m_iSelectedCellGate);
					m_PlacedCellGateObjects.erase(m_PlacedCellGateObjects.begin() + m_iSelectedCellGate);
					m_iSelectedCellGate = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Cell_Gate"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Cell_Gate_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedCellGate.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedCellGate.data(), sizeof(CCell_Gate::CELLGATE_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Big_Gate"))
		{
			ImGui::DragFloat3("Position##new", &m_InputBigGateDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputBigGateDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputBigGateDesc.vScale.x, 0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Big_Gate"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputBigGateDesc, &pObj);

				if (pObj)
				{
					m_PlacedBigGate.push_back(m_InputBigGateDesc);
					m_PlacedBigGateObjects.push_back(dynamic_pointer_cast<CBig_Gate>(pObj));
					m_iSelectedBigGate = static_cast<int32_t>(m_PlacedBigGate.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedBigGate.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedBigGate.size()); ++i)
			{
				const auto& p = m_PlacedBigGate[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedBigGate == i))
					m_iSelectedBigGate = i;
			}

			if (m_iSelectedBigGate >= 0 && m_iSelectedBigGate < static_cast<int32_t>(m_PlacedBigGate.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc     = m_PlacedBigGate[m_iSelectedBigGate];
				auto  pBigGate = m_PlacedBigGateObjects[m_iSelectedBigGate];
				bool  bDirty   = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pBigGate)
					Apply_Transform(pBigGate, desc);

				if (pBigGate)
				{
					ImGui::Separator();
					ImGui::Text("== Animation ==");

					uint32_t iNumAnims = pBigGate->Get_NumAnimations();
					int32_t  iCurAnim  = static_cast<int32_t>(pBigGate->Get_CurrentAnimIndex());

					if (ImGui::BeginCombo("Animation##edit",
						iNumAnims > 0 ? pBigGate->Get_AnimationName(iCurAnim) : "None"))
					{
						for (uint32_t i = 0; i < iNumAnims; ++i)
						{
							bool bSelected = (iCurAnim == static_cast<int32_t>(i));
							if (ImGui::Selectable(pBigGate->Get_AnimationName(i), bSelected))
								pBigGate->Set_AnimationIndex(i);

							if (bSelected)
								ImGui::SetItemDefaultFocus();
						}

						ImGui::EndCombo();
					}
				}

				ImGui::Separator();
				if (ImGui::Button("Delete##Big_Gate"))
				{
					if (pBigGate)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pBigGate);

					m_PlacedBigGate.erase(m_PlacedBigGate.begin() + m_iSelectedBigGate);
					m_PlacedBigGateObjects.erase(m_PlacedBigGateObjects.begin() + m_iSelectedBigGate);
					m_iSelectedBigGate = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Big_Gate"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Big_Gate_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedBigGate.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedBigGate.data(), sizeof(CBig_Gate::BIGGATE_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Shutter_Gate"))
		{
			ImGui::DragFloat3("Position##new", &m_InputShutterGateDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputShutterGateDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputShutterGateDesc.vScale.x, 0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Shutter_Gate"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputShutterGateDesc, &pObj);

				if (pObj)
				{
					m_PlacedShutterGate.push_back(m_InputShutterGateDesc);
					m_PlacedShutterGateObjects.push_back(dynamic_pointer_cast<CShutter_Gate>(pObj));
					m_iSelectedShutterGate = static_cast<int32_t>(m_PlacedShutterGate.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedShutterGate.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedShutterGate.size()); ++i)
			{
				const auto& p = m_PlacedShutterGate[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedShutterGate == i))
					m_iSelectedShutterGate = i;
			}

			if (m_iSelectedShutterGate >= 0 && m_iSelectedShutterGate < static_cast<int32_t>(m_PlacedShutterGate.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc         = m_PlacedShutterGate[m_iSelectedShutterGate];
				auto  pShutterGate = m_PlacedShutterGateObjects[m_iSelectedShutterGate];
				bool  bDirty       = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pShutterGate)
					Apply_Transform(pShutterGate, desc);

				if (pShutterGate)
				{
					ImGui::Separator();
					ImGui::Text("== Animation ==");

					uint32_t iNumAnims = pShutterGate->Get_NumAnimations();
					int32_t  iCurAnim  = static_cast<int32_t>(pShutterGate->Get_CurrentAnimIndex());

					if (ImGui::BeginCombo("Animation##edit",
						iNumAnims > 0 ? pShutterGate->Get_AnimationName(iCurAnim) : "None"))
					{
						for (uint32_t i = 0; i < iNumAnims; ++i)
						{
							bool bSelected = (iCurAnim == static_cast<int32_t>(i));
							if (ImGui::Selectable(pShutterGate->Get_AnimationName(i), bSelected))
								pShutterGate->Set_AnimationIndex(i);

							if (bSelected)
								ImGui::SetItemDefaultFocus();
						}

						ImGui::EndCombo();
					}
				}

				ImGui::Separator();
				if (ImGui::Button("Delete##Shutter_Gate"))
				{
					if (pShutterGate)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pShutterGate);

					m_PlacedShutterGate.erase(m_PlacedShutterGate.begin() + m_iSelectedShutterGate);
					m_PlacedShutterGateObjects.erase(m_PlacedShutterGateObjects.begin() + m_iSelectedShutterGate);
					m_iSelectedShutterGate = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Shutter_Gate"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Shutter_Gate_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedShutterGate.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedShutterGate.data(), sizeof(CShutter_Gate::SHUTTERGATE_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Stone_Gate"))
		{
			ImGui::DragFloat3("Position##new", &m_InputStoneGateDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputStoneGateDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputStoneGateDesc.vScale.x, 0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Stone_Gate"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputStoneGateDesc, &pObj);

				if (pObj)
				{
					m_PlacedStoneGate.push_back(m_InputStoneGateDesc);
					m_PlacedStoneGateObjects.push_back(dynamic_pointer_cast<CStone_Gate>(pObj));
					m_iSelectedStoneGate = static_cast<int32_t>(m_PlacedStoneGate.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedStoneGate.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedStoneGate.size()); ++i)
			{
				const auto& p = m_PlacedStoneGate[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedStoneGate == i))
					m_iSelectedStoneGate = i;
			}

			if (m_iSelectedStoneGate >= 0 && m_iSelectedStoneGate < static_cast<int32_t>(m_PlacedStoneGate.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc       = m_PlacedStoneGate[m_iSelectedStoneGate];
				auto  pStoneGate = m_PlacedStoneGateObjects[m_iSelectedStoneGate];
				bool  bDirty     = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pStoneGate)
					Apply_Transform(pStoneGate, desc);

				if (pStoneGate)
				{
					ImGui::Separator();
					ImGui::Text("== Animation ==");

					uint32_t iNumAnims = pStoneGate->Get_NumAnimations();
					int32_t  iCurAnim  = static_cast<int32_t>(pStoneGate->Get_CurrentAnimIndex());

					if (ImGui::BeginCombo("Animation##edit",
						iNumAnims > 0 ? pStoneGate->Get_AnimationName(iCurAnim) : "None"))
					{
						for (uint32_t i = 0; i < iNumAnims; ++i)
						{
							bool bSelected = (iCurAnim == static_cast<int32_t>(i));
							if (ImGui::Selectable(pStoneGate->Get_AnimationName(i), bSelected))
								pStoneGate->Set_AnimationIndex(i);

							if (bSelected)
								ImGui::SetItemDefaultFocus();
						}

						ImGui::EndCombo();
					}
				}

				ImGui::Separator();
				if (ImGui::Button("Delete##Stone_Gate"))
				{
					if (pStoneGate)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pStoneGate);

					m_PlacedStoneGate.erase(m_PlacedStoneGate.begin() + m_iSelectedStoneGate);
					m_PlacedStoneGateObjects.erase(m_PlacedStoneGateObjects.begin() + m_iSelectedStoneGate);
					m_iSelectedStoneGate = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Stone_Gate"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Stone_Gate_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedStoneGate.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedStoneGate.data(), sizeof(CStone_Gate::STONEGATE_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Elite_Knight"))
		{
			ImGui::DragFloat3("Position##new", &m_InputEliteKnightDesc.vPosition.x, 0.1f);
			ImGui::SliderFloat("Rotation##new", &m_InputEliteKnightDesc.fRotation, 0.f, 359.f);
			ImGui::DragFloat3("Scale##new", &m_InputEliteKnightDesc.vScale.x, 0.01f, 0.01f, 100.f);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Elite_Knight"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputEliteKnightDesc, &pObj);

				if (pObj)
				{
					m_PlacedEliteKnight.push_back(m_InputEliteKnightDesc);
					m_PlacedEliteKnightObjects.push_back(dynamic_pointer_cast<CElite_Knight>(pObj));
					m_iSelectedEliteKnight = static_cast<int32_t>(m_PlacedEliteKnight.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedEliteKnight.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedEliteKnight.size()); ++i)
			{
				const auto& p = m_PlacedEliteKnight[i];
				char label[64];
				sprintf_s(label, "[%d] (%.1f, %.1f, %.1f)", i,
					p.vPosition.x, p.vPosition.y, p.vPosition.z);

				if (ImGui::Selectable(label, m_iSelectedEliteKnight == i))
					m_iSelectedEliteKnight = i;
			}

			if (m_iSelectedEliteKnight >= 0 && m_iSelectedEliteKnight < static_cast<int32_t>(m_PlacedEliteKnight.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc        = m_PlacedEliteKnight[m_iSelectedEliteKnight];
				auto  pEliteKnight = m_PlacedEliteKnightObjects[m_iSelectedEliteKnight];
				bool  bDirty      = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::SliderFloat("Rotation##edit", &desc.fRotation, 0.f, 359.f);
				bDirty |= ImGui::DragFloat3("Scale##edit", &desc.vScale.x, 0.01f, 0.01f, 100.f);

				if (bDirty && pEliteKnight)
					Apply_Transform(pEliteKnight, desc);

				ImGui::Separator();
				if (ImGui::Button("Delete##Elite_Knight"))
				{
					if (pEliteKnight)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pEliteKnight);

					m_PlacedEliteKnight.erase(m_PlacedEliteKnight.begin() + m_iSelectedEliteKnight);
					m_PlacedEliteKnightObjects.erase(m_PlacedEliteKnightObjects.begin() + m_iSelectedEliteKnight);
					m_iSelectedEliteKnight = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Elite_Knight"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Elite_Knight_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedEliteKnight.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedEliteKnight.data(), sizeof(CElite_Knight::ELITEKNIGHT_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Item"))
		{
			const char* itemNames[] = {
				"ESTUS_FLASK",
				"KEY_START_AREA", "KEY_BASEMENT", "KEY_SECOND_FLOOR",
				"STRAIGHT_SWORD_HILT", "DRAKE_SWORD", "SPIDER_SHIELD",
				"ELITE_KNIGHT_HEAD", "ELITE_KNIGHT_BODY", "ELITE_KNIGHT_ARM", "ELITE_KNIGHT_LEG",
			};

			ImGui::DragFloat3("Position##new", &m_InputItemDesc.vPosition.x, 0.1f);

			int32_t iItemID = static_cast<int32_t>(m_InputItemDesc.eItemID);
			if (ImGui::Combo("Item##new", &iItemID, itemNames, 11))
				m_InputItemDesc.eItemID = static_cast<ITEM_ID>(iItemID);

			ImGui::DragInt("Count##new", &m_InputItemDesc.iCount, 1.f, 1, 99);
			ImGui::ColorEdit3("Glow Color##new", &m_InputItemDesc.vColor.x);

			if (ImGui::Button("Add"))
			{
				shared_ptr<CGameObject> pObj;
				CGameInstance::Get().Add_GameObject_to_Layer(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Item"),
					ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), &m_InputItemDesc, &pObj);

				if (pObj)
				{
					m_PlacedItem.push_back(m_InputItemDesc);
					m_PlacedItemObjects.push_back(dynamic_pointer_cast<CItem>(pObj));
					m_iSelectedItem = static_cast<int32_t>(m_PlacedItem.size()) - 1;
				}
			}

			ImGui::Separator();
			ImGui::Text("Placed : %d", static_cast<int32_t>(m_PlacedItem.size()));

			for (int32_t i = 0; i < static_cast<int32_t>(m_PlacedItem.size()); ++i)
			{
				const auto& p = m_PlacedItem[i];
				char label[64];
				sprintf_s(label, "[%d] %s x%d", i,
					itemNames[ETOUI(p.eItemID)], p.iCount);

				if (ImGui::Selectable(label, m_iSelectedItem == i))
					m_iSelectedItem = i;
			}

			if (m_iSelectedItem >= 0 && m_iSelectedItem < static_cast<int32_t>(m_PlacedItem.size()))
			{
				ImGui::Separator();
				ImGui::Text("== Transform ==");

				auto& desc   = m_PlacedItem[m_iSelectedItem];
				auto  pItem  = m_PlacedItemObjects[m_iSelectedItem];
				bool  bDirty = false;

				bDirty |= ImGui::DragFloat3("Position##edit", &desc.vPosition.x, 0.1f);
				bDirty |= ImGui::ColorEdit3("Glow Color##edit", &desc.vColor.x);

				if (bDirty && pItem)
					Apply_Transform(pItem, desc);

				ImGui::Separator();
				if (ImGui::Button("Delete##Item"))
				{
					if (pItem)
						CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::TOOL), TEXT("Layer_Object"), pItem);

					m_PlacedItem.erase(m_PlacedItem.begin() + m_iSelectedItem);
					m_PlacedItemObjects.erase(m_PlacedItemObjects.begin() + m_iSelectedItem);
					m_iSelectedItem = -1;
				}
			}

			ImGui::Separator();
			if (ImGui::Button("Save##Item"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/Item_Placements.dat", "wb");
				if (fp)
				{
					uint32_t iCount = static_cast<uint32_t>(m_PlacedItem.size());
					fwrite(&iCount, sizeof(uint32_t), 1, fp);
					fwrite(m_PlacedItem.data(), sizeof(CItem::ITEM_DESC), iCount, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("HUD"))
		{
			bool bDirty = false;

			bDirty |= ImGui::DragFloat("X##hud", &m_InputHUDDesc.fX, 1.f);
			bDirty |= ImGui::DragFloat("Y##hud", &m_InputHUDDesc.fY, 1.f);
			bDirty |= ImGui::DragFloat("SizeX##hud", &m_InputHUDDesc.fSizeX, 1.f);
			bDirty |= ImGui::DragFloat("SizeY##hud", &m_InputHUDDesc.fSizeY, 1.f);

			if (bDirty && m_pHUDEquipObject)
				m_pHUDEquipObject->Set_Rect(m_InputHUDDesc.fX, m_InputHUDDesc.fY, m_InputHUDDesc.fSizeX, m_InputHUDDesc.fSizeY);

			ImGui::Separator();
			if (ImGui::Button("Save##HUD"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_Equip_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputHUDDesc, sizeof(CHUD_Equip::HUD_EQUIP_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("HP Gauge");

			ImGui::Text("Frame");
			bool bHPDirty = false;
			bHPDirty |= ImGui::DragFloat("X##hp", &m_InputHPGaugeDesc.fX, 1.f);
			bHPDirty |= ImGui::DragFloat("Y##hp", &m_InputHPGaugeDesc.fY, 1.f);
			bHPDirty |= ImGui::DragFloat("SizeX##hp", &m_InputHPGaugeDesc.fSizeX, 1.f);
			bHPDirty |= ImGui::DragFloat("SizeY##hp", &m_InputHPGaugeDesc.fSizeY, 1.f);

			if (bHPDirty && m_pHPGaugeObject)
				m_pHPGaugeObject->Set_Rect(m_InputHPGaugeDesc.fX, m_InputHPGaugeDesc.fY, m_InputHPGaugeDesc.fSizeX, m_InputHPGaugeDesc.fSizeY);

			ImGui::Text("Fill");
			bool bHPFillRectDirty = false;
			bHPFillRectDirty |= ImGui::DragFloat("X##hpfill", &m_InputHPGaugeDesc.fFillX, 1.f);
			bHPFillRectDirty |= ImGui::DragFloat("Y##hpfill", &m_InputHPGaugeDesc.fFillY, 1.f);
			bHPFillRectDirty |= ImGui::DragFloat("SizeX##hpfill", &m_InputHPGaugeDesc.fFillSizeX, 1.f);
			bHPFillRectDirty |= ImGui::DragFloat("SizeY##hpfill", &m_InputHPGaugeDesc.fFillSizeY, 1.f);

			if (bHPFillRectDirty && m_pHPGaugeObject)
				m_pHPGaugeObject->Set_FillRect(m_InputHPGaugeDesc.fFillX, m_InputHPGaugeDesc.fFillY, m_InputHPGaugeDesc.fFillSizeX, m_InputHPGaugeDesc.fFillSizeY);

			if (ImGui::SliderFloat("Fill##hp", &m_InputHPGaugeDesc.fFillRatio, 0.f, 1.f) && m_pHPGaugeObject)
				m_pHPGaugeObject->Set_FillRatio(m_InputHPGaugeDesc.fFillRatio);

			if (ImGui::Button("Save##HPGauge"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_HPGauge_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputHPGaugeDesc, sizeof(CHUD_Gauge::HUD_GAUGE_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("Stamina Gauge");

			ImGui::Text("Frame");
			bool bStaminaDirty = false;
			bStaminaDirty |= ImGui::DragFloat("X##stamina", &m_InputStaminaGaugeDesc.fX, 1.f);
			bStaminaDirty |= ImGui::DragFloat("Y##stamina", &m_InputStaminaGaugeDesc.fY, 1.f);
			bStaminaDirty |= ImGui::DragFloat("SizeX##stamina", &m_InputStaminaGaugeDesc.fSizeX, 1.f);
			bStaminaDirty |= ImGui::DragFloat("SizeY##stamina", &m_InputStaminaGaugeDesc.fSizeY, 1.f);

			if (bStaminaDirty && m_pStaminaGaugeObject)
				m_pStaminaGaugeObject->Set_Rect(m_InputStaminaGaugeDesc.fX, m_InputStaminaGaugeDesc.fY, m_InputStaminaGaugeDesc.fSizeX, m_InputStaminaGaugeDesc.fSizeY);

			ImGui::Text("Fill");
			bool bStaminaFillRectDirty = false;
			bStaminaFillRectDirty |= ImGui::DragFloat("X##staminafill", &m_InputStaminaGaugeDesc.fFillX, 1.f);
			bStaminaFillRectDirty |= ImGui::DragFloat("Y##staminafill", &m_InputStaminaGaugeDesc.fFillY, 1.f);
			bStaminaFillRectDirty |= ImGui::DragFloat("SizeX##staminafill", &m_InputStaminaGaugeDesc.fFillSizeX, 1.f);
			bStaminaFillRectDirty |= ImGui::DragFloat("SizeY##staminafill", &m_InputStaminaGaugeDesc.fFillSizeY, 1.f);

			if (bStaminaFillRectDirty && m_pStaminaGaugeObject)
				m_pStaminaGaugeObject->Set_FillRect(m_InputStaminaGaugeDesc.fFillX, m_InputStaminaGaugeDesc.fFillY, m_InputStaminaGaugeDesc.fFillSizeX, m_InputStaminaGaugeDesc.fFillSizeY);

			if (ImGui::SliderFloat("Fill##stamina", &m_InputStaminaGaugeDesc.fFillRatio, 0.f, 1.f) && m_pStaminaGaugeObject)
				m_pStaminaGaugeObject->Set_FillRatio(m_InputStaminaGaugeDesc.fFillRatio);

			if (ImGui::Button("Save##StaminaGauge"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_StaminaGauge_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputStaminaGaugeDesc, sizeof(CHUD_Gauge::HUD_GAUGE_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("Boss HP Gauge");

			/* 게임 중엔 보스 조우 전까지 숨겨져 있으니, 패널이 열려있는 동안은 강제로 보이게 함 */
			if (m_pBossGaugeObject)
				m_pBossGaugeObject->Set_Visible(true);

			ImGui::Text("Frame");
			bool bBossGaugeDirty = false;
			bBossGaugeDirty |= ImGui::DragFloat("X##bossgaugeframe", &m_InputBossGaugeDesc.fX, 1.f);
			bBossGaugeDirty |= ImGui::DragFloat("Y##bossgaugeframe", &m_InputBossGaugeDesc.fY, 1.f);
			bBossGaugeDirty |= ImGui::DragFloat("SizeX##bossgaugeframe", &m_InputBossGaugeDesc.fSizeX, 1.f);
			bBossGaugeDirty |= ImGui::DragFloat("SizeY##bossgaugeframe", &m_InputBossGaugeDesc.fSizeY, 1.f);

			if (bBossGaugeDirty && m_pBossGaugeObject)
				m_pBossGaugeObject->Set_Rect(m_InputBossGaugeDesc.fX, m_InputBossGaugeDesc.fY, m_InputBossGaugeDesc.fSizeX, m_InputBossGaugeDesc.fSizeY);

			ImGui::Text("Fill");
			bool bBossGaugeFillRectDirty = false;
			bBossGaugeFillRectDirty |= ImGui::DragFloat("X##bossgaugefill", &m_InputBossGaugeDesc.fFillX, 1.f);
			bBossGaugeFillRectDirty |= ImGui::DragFloat("Y##bossgaugefill", &m_InputBossGaugeDesc.fFillY, 1.f);
			bBossGaugeFillRectDirty |= ImGui::DragFloat("SizeX##bossgaugefill", &m_InputBossGaugeDesc.fFillSizeX, 1.f);
			bBossGaugeFillRectDirty |= ImGui::DragFloat("SizeY##bossgaugefill", &m_InputBossGaugeDesc.fFillSizeY, 1.f);

			if (bBossGaugeFillRectDirty && m_pBossGaugeObject)
				m_pBossGaugeObject->Set_FillRect(m_InputBossGaugeDesc.fFillX, m_InputBossGaugeDesc.fFillY, m_InputBossGaugeDesc.fFillSizeX, m_InputBossGaugeDesc.fFillSizeY);

			static f32_t fBossGaugeFillPreview = 1.f;
			if (ImGui::SliderFloat("Fill Ratio##bossgauge", &fBossGaugeFillPreview, 0.f, 1.f) && m_pBossGaugeObject)
				m_pBossGaugeObject->Set_FillRatio(fBossGaugeFillPreview);

			bool bBossGaugeNameDirty = false;
			bBossGaugeNameDirty |= ImGui::DragFloat("NameX##bossgauge", &m_InputBossGaugeDesc.fNameX, 1.f);
			bBossGaugeNameDirty |= ImGui::DragFloat("NameY##bossgauge", &m_InputBossGaugeDesc.fNameY, 1.f);

			if (bBossGaugeNameDirty && m_pBossGaugeObject)
				m_pBossGaugeObject->Set_NamePosition(m_InputBossGaugeDesc.fNameX, m_InputBossGaugeDesc.fNameY);

			if (ImGui::Button("Save##BossGauge"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_BossGauge_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputBossGaugeDesc, sizeof(CHUD_Boss_Gauge::HUD_BOSS_GAUGE_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("Monster HP Gauge");

			/* 데미지/락온 표시 로직은 미구현 — 툴에서는 배치 확인을 위해 강제로 보이게 함 */
			if (m_pMonsterGaugeObject)
				m_pMonsterGaugeObject->Set_Visible(true);

			ImGui::Text("Frame");
			bool bMonsterGaugeDirty = false;
			bMonsterGaugeDirty |= ImGui::DragFloat("X##monstergaugeframe", &m_InputMonsterGaugeDesc.fX, 1.f);
			bMonsterGaugeDirty |= ImGui::DragFloat("Y##monstergaugeframe", &m_InputMonsterGaugeDesc.fY, 1.f);
			bMonsterGaugeDirty |= ImGui::DragFloat("SizeX##monstergaugeframe", &m_InputMonsterGaugeDesc.fSizeX, 1.f);
			bMonsterGaugeDirty |= ImGui::DragFloat("SizeY##monstergaugeframe", &m_InputMonsterGaugeDesc.fSizeY, 1.f);

			if (bMonsterGaugeDirty && m_pMonsterGaugeObject)
				m_pMonsterGaugeObject->Set_Rect(m_InputMonsterGaugeDesc.fX, m_InputMonsterGaugeDesc.fY, m_InputMonsterGaugeDesc.fSizeX, m_InputMonsterGaugeDesc.fSizeY);

			ImGui::Text("Fill");
			bool bMonsterGaugeFillRectDirty = false;
			bMonsterGaugeFillRectDirty |= ImGui::DragFloat("X##monstergaugefill", &m_InputMonsterGaugeDesc.fFillX, 1.f);
			bMonsterGaugeFillRectDirty |= ImGui::DragFloat("Y##monstergaugefill", &m_InputMonsterGaugeDesc.fFillY, 1.f);
			bMonsterGaugeFillRectDirty |= ImGui::DragFloat("SizeX##monstergaugefill", &m_InputMonsterGaugeDesc.fFillSizeX, 1.f);
			bMonsterGaugeFillRectDirty |= ImGui::DragFloat("SizeY##monstergaugefill", &m_InputMonsterGaugeDesc.fFillSizeY, 1.f);

			if (bMonsterGaugeFillRectDirty && m_pMonsterGaugeObject)
				m_pMonsterGaugeObject->Set_FillRect(m_InputMonsterGaugeDesc.fFillX, m_InputMonsterGaugeDesc.fFillY, m_InputMonsterGaugeDesc.fFillSizeX, m_InputMonsterGaugeDesc.fFillSizeY);

			static f32_t fMonsterGaugeFillPreview = 1.f;
			if (ImGui::SliderFloat("Fill Ratio##monstergauge", &fMonsterGaugeFillPreview, 0.f, 1.f) && m_pMonsterGaugeObject)
				m_pMonsterGaugeObject->Set_FillRatio(fMonsterGaugeFillPreview);

			if (ImGui::Button("Save##MonsterGauge"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_MonsterGauge_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputMonsterGaugeDesc, sizeof(CHUD_Monster_Gauge::HUD_MONSTER_GAUGE_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("LockOn Reticle");

			if (m_pLockOnReticleObject)
				m_pLockOnReticleObject->Set_Visible(true);

			bool bReticleDirty = false;
			bReticleDirty |= ImGui::DragFloat("X##reticle", &m_InputLockOnReticleDesc.fX, 1.f);
			bReticleDirty |= ImGui::DragFloat("Y##reticle", &m_InputLockOnReticleDesc.fY, 1.f);
			bReticleDirty |= ImGui::DragFloat("SizeX##reticle", &m_InputLockOnReticleDesc.fSizeX, 1.f);
			bReticleDirty |= ImGui::DragFloat("SizeY##reticle", &m_InputLockOnReticleDesc.fSizeY, 1.f);

			if (bReticleDirty && m_pLockOnReticleObject)
				m_pLockOnReticleObject->Set_Rect(m_InputLockOnReticleDesc.fX, m_InputLockOnReticleDesc.fY, m_InputLockOnReticleDesc.fSizeX, m_InputLockOnReticleDesc.fSizeY);

			if (ImGui::Button("Save##LockOnReticle"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_LockOnReticle_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputLockOnReticleDesc, sizeof(CHUD_LockOn_Reticle::HUD_LOCKON_RETICLE_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("HUD Icon");

			bool bIconDirty = false;
			bIconDirty |= ImGui::DragFloat("X##icon", &m_InputHUDIconDesc.fX, 1.f);
			bIconDirty |= ImGui::DragFloat("Y##icon", &m_InputHUDIconDesc.fY, 1.f);
			bIconDirty |= ImGui::DragFloat("SizeX##icon", &m_InputHUDIconDesc.fSizeX, 1.f);
			bIconDirty |= ImGui::DragFloat("SizeY##icon", &m_InputHUDIconDesc.fSizeY, 1.f);

			if (bIconDirty && m_pHUDIconObject)
				m_pHUDIconObject->Set_Rect(m_InputHUDIconDesc.fX, m_InputHUDIconDesc.fY, m_InputHUDIconDesc.fSizeX, m_InputHUDIconDesc.fSizeY);

			if (ImGui::Button("Save##HUDIcon"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_Icon_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputHUDIconDesc, sizeof(CHUD_Icon::HUD_ICON_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("HUD Interact");

			bool bInteractDirty = false;
			bInteractDirty |= ImGui::DragFloat("X##interact", &m_InputHUDInteractDesc.fX, 1.f);
			bInteractDirty |= ImGui::DragFloat("Y##interact", &m_InputHUDInteractDesc.fY, 1.f);
			bInteractDirty |= ImGui::DragFloat("SizeX##interact", &m_InputHUDInteractDesc.fSizeX, 1.f);
			bInteractDirty |= ImGui::DragFloat("SizeY##interact", &m_InputHUDInteractDesc.fSizeY, 1.f);

			if (bInteractDirty && m_pHUDInteractObject)
				m_pHUDInteractObject->Set_Rect(m_InputHUDInteractDesc.fX, m_InputHUDInteractDesc.fY, m_InputHUDInteractDesc.fSizeX, m_InputHUDInteractDesc.fSizeY);

			if (ImGui::Button("Save##HUDInteract"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_Interact_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputHUDInteractDesc, sizeof(CHUD_Interact::HUD_INTERACT_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("HUD Gain");

			/* 자동 숨김 타이머가 있으니 패널이 열려있는 동안은 계속 갱신해서 항상 보이게 함 */
			if (m_pHUDGainObject)
				m_pHUDGainObject->Show(ITEM_ID::ESTUS_FLASK, 3);

			bool bGainDirty = false;
			bGainDirty |= ImGui::DragFloat("X##gain", &m_InputHUDGainDesc.fX, 1.f);
			bGainDirty |= ImGui::DragFloat("Y##gain", &m_InputHUDGainDesc.fY, 1.f);
			bGainDirty |= ImGui::DragFloat("SizeX##gain", &m_InputHUDGainDesc.fSizeX, 1.f);
			bGainDirty |= ImGui::DragFloat("SizeY##gain", &m_InputHUDGainDesc.fSizeY, 1.f);

			if (bGainDirty && m_pHUDGainObject)
				m_pHUDGainObject->Set_Rect(m_InputHUDGainDesc.fX, m_InputHUDGainDesc.fY, m_InputHUDGainDesc.fSizeX, m_InputHUDGainDesc.fSizeY);

			bool bGainIconDirty = false;
			bGainIconDirty |= ImGui::DragFloat("IconX##gain", &m_InputHUDGainDesc.fIconX, 1.f);
			bGainIconDirty |= ImGui::DragFloat("IconY##gain", &m_InputHUDGainDesc.fIconY, 1.f);
			bGainIconDirty |= ImGui::DragFloat("IconSize##gain", &m_InputHUDGainDesc.fIconSize, 1.f);

			if (bGainIconDirty && m_pHUDGainObject)
				m_pHUDGainObject->Set_IconRect(m_InputHUDGainDesc.fIconX, m_InputHUDGainDesc.fIconY, m_InputHUDGainDesc.fIconSize);

			bool bGainNameDirty = false;
			bGainNameDirty |= ImGui::DragFloat("NameX##gain", &m_InputHUDGainDesc.fNameX, 1.f);
			bGainNameDirty |= ImGui::DragFloat("NameY##gain", &m_InputHUDGainDesc.fNameY, 1.f);

			if (bGainNameDirty && m_pHUDGainObject)
				m_pHUDGainObject->Set_NamePosition(m_InputHUDGainDesc.fNameX, m_InputHUDGainDesc.fNameY);

			bool bGainCountDirty = false;
			bGainCountDirty |= ImGui::DragFloat("CountX##gain", &m_InputHUDGainDesc.fCountX, 1.f);
			bGainCountDirty |= ImGui::DragFloat("CountY##gain", &m_InputHUDGainDesc.fCountY, 1.f);

			if (bGainCountDirty && m_pHUDGainObject)
				m_pHUDGainObject->Set_CountPosition(m_InputHUDGainDesc.fCountX, m_InputHUDGainDesc.fCountY);

			if (ImGui::Button("Save##HUDGain"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_Gain_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputHUDGainDesc, sizeof(CHUD_Gain::HUD_GAIN_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("HUD Title (Menu21)");

			bool bTitleDirty = false;
			bTitleDirty |= ImGui::DragFloat("X##title", &m_InputHUDTitleDesc.fX, 1.f);
			bTitleDirty |= ImGui::DragFloat("Y##title", &m_InputHUDTitleDesc.fY, 1.f);
			bTitleDirty |= ImGui::DragFloat("SizeX##title", &m_InputHUDTitleDesc.fSizeX, 1.f);
			bTitleDirty |= ImGui::DragFloat("SizeY##title", &m_InputHUDTitleDesc.fSizeY, 1.f);

			if (bTitleDirty && m_pHUDTitleObject)
				m_pHUDTitleObject->Set_Rect(m_InputHUDTitleDesc.fX, m_InputHUDTitleDesc.fY, m_InputHUDTitleDesc.fSizeX, m_InputHUDTitleDesc.fSizeY);

			bool bTitleUVDirty = false;
			bTitleUVDirty |= ImGui::DragFloat2("UV Offset##title", &m_InputHUDTitleDesc.vUVOffset.x, 0.001f);
			bTitleUVDirty |= ImGui::DragFloat2("UV Scale##title", &m_InputHUDTitleDesc.vUVScale.x, 0.001f);

			if (bTitleUVDirty && m_pHUDTitleObject)
				m_pHUDTitleObject->Set_UV(m_InputHUDTitleDesc.vUVOffset, m_InputHUDTitleDesc.vUVScale);

			if (ImGui::Button("Save##HUDTitle"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_Title_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputHUDTitleDesc, sizeof(CHUD_Title::HUD_TITLE_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("Weapon Slot Icon");

			bool bWeaponSlotDirty = false;
			bWeaponSlotDirty |= ImGui::DragFloat("X##weaponslot", &m_InputWeaponSlotIconDesc.fX, 1.f);
			bWeaponSlotDirty |= ImGui::DragFloat("Y##weaponslot", &m_InputWeaponSlotIconDesc.fY, 1.f);
			bWeaponSlotDirty |= ImGui::DragFloat("SizeX##weaponslot", &m_InputWeaponSlotIconDesc.fSizeX, 1.f);
			bWeaponSlotDirty |= ImGui::DragFloat("SizeY##weaponslot", &m_InputWeaponSlotIconDesc.fSizeY, 1.f);

			if (bWeaponSlotDirty && m_pWeaponSlotIconObject)
				m_pWeaponSlotIconObject->Set_Rect(m_InputWeaponSlotIconDesc.fX, m_InputWeaponSlotIconDesc.fY, m_InputWeaponSlotIconDesc.fSizeX, m_InputWeaponSlotIconDesc.fSizeY);

			if (ImGui::Button("Save##WeaponSlotIcon"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Weapon_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputWeaponSlotIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("Shield Slot Icon");

			bool bShieldSlotDirty = false;
			bShieldSlotDirty |= ImGui::DragFloat("X##shieldslot", &m_InputShieldSlotIconDesc.fX, 1.f);
			bShieldSlotDirty |= ImGui::DragFloat("Y##shieldslot", &m_InputShieldSlotIconDesc.fY, 1.f);
			bShieldSlotDirty |= ImGui::DragFloat("SizeX##shieldslot", &m_InputShieldSlotIconDesc.fSizeX, 1.f);
			bShieldSlotDirty |= ImGui::DragFloat("SizeY##shieldslot", &m_InputShieldSlotIconDesc.fSizeY, 1.f);

			if (bShieldSlotDirty && m_pShieldSlotIconObject)
				m_pShieldSlotIconObject->Set_Rect(m_InputShieldSlotIconDesc.fX, m_InputShieldSlotIconDesc.fY, m_InputShieldSlotIconDesc.fSizeX, m_InputShieldSlotIconDesc.fSizeY);

			if (ImGui::Button("Save##ShieldSlotIcon"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Shield_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputShieldSlotIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("Potion Slot Icon");

			bool bPotionSlotDirty = false;
			bPotionSlotDirty |= ImGui::DragFloat("X##potionslot", &m_InputPotionSlotIconDesc.fX, 1.f);
			bPotionSlotDirty |= ImGui::DragFloat("Y##potionslot", &m_InputPotionSlotIconDesc.fY, 1.f);
			bPotionSlotDirty |= ImGui::DragFloat("SizeX##potionslot", &m_InputPotionSlotIconDesc.fSizeX, 1.f);
			bPotionSlotDirty |= ImGui::DragFloat("SizeY##potionslot", &m_InputPotionSlotIconDesc.fSizeY, 1.f);

			if (bPotionSlotDirty && m_pPotionSlotIconObject)
				m_pPotionSlotIconObject->Set_Rect(m_InputPotionSlotIconDesc.fX, m_InputPotionSlotIconDesc.fY, m_InputPotionSlotIconDesc.fSizeX, m_InputPotionSlotIconDesc.fSizeY);

			if (ImGui::Button("Save##PotionSlotIcon"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Potion_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputPotionSlotIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Separator();
			ImGui::Text("Menu Window");

			bool bMenuDirty = false;
			bMenuDirty |= ImGui::DragFloat("X##menu", &m_InputMenuDesc.fX, 1.f);
			bMenuDirty |= ImGui::DragFloat("Y##menu", &m_InputMenuDesc.fY, 1.f);
			bMenuDirty |= ImGui::DragFloat("SizeX##menu", &m_InputMenuDesc.fSizeX, 1.f);
			bMenuDirty |= ImGui::DragFloat("SizeY##menu", &m_InputMenuDesc.fSizeY, 1.f);

			if (bMenuDirty && m_pMenuObject)
				m_pMenuObject->Set_Rect(m_InputMenuDesc.fX, m_InputMenuDesc.fY, m_InputMenuDesc.fSizeX, m_InputMenuDesc.fSizeY);

			ImGui::Text("Inven Icon");

			bool bMenuInvenIconDirty = false;
			bMenuInvenIconDirty |= ImGui::DragFloat("X##meninven", &m_InputMenuDesc.fInvenIconX, 1.f);
			bMenuInvenIconDirty |= ImGui::DragFloat("Y##meninven", &m_InputMenuDesc.fInvenIconY, 1.f);
			bMenuInvenIconDirty |= ImGui::DragFloat("SizeX##meninven", &m_InputMenuDesc.fInvenIconSizeX, 1.f);
			bMenuInvenIconDirty |= ImGui::DragFloat("SizeY##meninven", &m_InputMenuDesc.fInvenIconSizeY, 1.f);

			if (bMenuInvenIconDirty && m_pMenuObject)
				m_pMenuObject->Set_InvenIconRect(m_InputMenuDesc.fInvenIconX, m_InputMenuDesc.fInvenIconY, m_InputMenuDesc.fInvenIconSizeX, m_InputMenuDesc.fInvenIconSizeY);

			ImGui::Text("Equip Icon");

			bool bMenuEquipIconDirty = false;
			bMenuEquipIconDirty |= ImGui::DragFloat("X##menequip", &m_InputMenuDesc.fEquipIconX, 1.f);
			bMenuEquipIconDirty |= ImGui::DragFloat("Y##menequip", &m_InputMenuDesc.fEquipIconY, 1.f);
			bMenuEquipIconDirty |= ImGui::DragFloat("SizeX##menequip", &m_InputMenuDesc.fEquipIconSizeX, 1.f);
			bMenuEquipIconDirty |= ImGui::DragFloat("SizeY##menequip", &m_InputMenuDesc.fEquipIconSizeY, 1.f);

			if (bMenuEquipIconDirty && m_pMenuObject)
				m_pMenuObject->Set_EquipIconRect(m_InputMenuDesc.fEquipIconX, m_InputMenuDesc.fEquipIconY, m_InputMenuDesc.fEquipIconSizeX, m_InputMenuDesc.fEquipIconSizeY);

			if (ImGui::Button("Save##Menu"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_Menu_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputMenuDesc, sizeof(CMenu::MENU_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Text("Menu Tooltip Text");

			bool bMenuTooltipDirty = false;
			bMenuTooltipDirty |= ImGui::DragFloat("X##mentooltip", &m_InputMenuTooltipDesc.fX, 1.f);
			bMenuTooltipDirty |= ImGui::DragFloat("Y##mentooltip", &m_InputMenuTooltipDesc.fY, 1.f);
			bMenuTooltipDirty |= ImGui::DragFloat("Scale##mentooltip", &m_InputMenuTooltipDesc.fScale, 0.01f);

			if (bMenuTooltipDirty && m_pMenuTooltipTextObject)
			{
				m_pMenuTooltipTextObject->Set_Position(m_InputMenuTooltipDesc.fX, m_InputMenuTooltipDesc.fY);
				m_pMenuTooltipTextObject->Set_Scale(m_InputMenuTooltipDesc.fScale);
			}

			if (ImGui::Button("Save##MenuTooltip"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_MenuTooltip_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputMenuTooltipDesc, sizeof(CText::TEXT_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Text("Equip Window Frame");

			bool bEquipWindowDirty = false;
			bEquipWindowDirty |= ImGui::DragFloat("X##equipwindow", &m_InputEquipWindowDesc.fX, 1.f);
			bEquipWindowDirty |= ImGui::DragFloat("Y##equipwindow", &m_InputEquipWindowDesc.fY, 1.f);
			bEquipWindowDirty |= ImGui::DragFloat("SizeX##equipwindow", &m_InputEquipWindowDesc.fSizeX, 1.f);
			bEquipWindowDirty |= ImGui::DragFloat("SizeY##equipwindow", &m_InputEquipWindowDesc.fSizeY, 1.f);

			if (bEquipWindowDirty && m_pEquipWindowObject)
				m_pEquipWindowObject->Set_Rect(m_InputEquipWindowDesc.fX, m_InputEquipWindowDesc.fY, m_InputEquipWindowDesc.fSizeX, m_InputEquipWindowDesc.fSizeY);

			ImGui::Text("Equip Window - Icon");

			bool bEquipIconDirty = false;
			bEquipIconDirty |= ImGui::DragFloat("X##equipicon", &m_InputEquipWindowDesc.fIconX, 1.f);
			bEquipIconDirty |= ImGui::DragFloat("Y##equipicon", &m_InputEquipWindowDesc.fIconY, 1.f);
			bEquipIconDirty |= ImGui::DragFloat("SizeX##equipicon", &m_InputEquipWindowDesc.fIconSizeX, 1.f);
			bEquipIconDirty |= ImGui::DragFloat("SizeY##equipicon", &m_InputEquipWindowDesc.fIconSizeY, 1.f);

			if (bEquipIconDirty && m_pEquipWindowObject)
				m_pEquipWindowObject->Set_IconRect(m_InputEquipWindowDesc.fIconX, m_InputEquipWindowDesc.fIconY, m_InputEquipWindowDesc.fIconSizeX, m_InputEquipWindowDesc.fIconSizeY);

			ImGui::Text("Equip Window - Weapon Type Icon");

			bool bWeaponTypeIconDirty = false;
			bWeaponTypeIconDirty |= ImGui::DragFloat("X##weapontypeicon", &m_InputEquipWindowDesc.fWeaponTypeIconX, 1.f);
			bWeaponTypeIconDirty |= ImGui::DragFloat("Y##weapontypeicon", &m_InputEquipWindowDesc.fWeaponTypeIconY, 1.f);
			bWeaponTypeIconDirty |= ImGui::DragFloat("SizeX##weapontypeicon", &m_InputEquipWindowDesc.fWeaponTypeIconSizeX, 1.f);
			bWeaponTypeIconDirty |= ImGui::DragFloat("SizeY##weapontypeicon", &m_InputEquipWindowDesc.fWeaponTypeIconSizeY, 1.f);

			if (bWeaponTypeIconDirty && m_pEquipWindowObject)
				m_pEquipWindowObject->Set_WeaponTypeIconRect(m_InputEquipWindowDesc.fWeaponTypeIconX, m_InputEquipWindowDesc.fWeaponTypeIconY, m_InputEquipWindowDesc.fWeaponTypeIconSizeX, m_InputEquipWindowDesc.fWeaponTypeIconSizeY);

			ImGui::Text("Equip Window - Shield Type Icon");

			bool bShieldTypeIconDirty = false;
			bShieldTypeIconDirty |= ImGui::DragFloat("X##shieldtypeicon", &m_InputEquipWindowDesc.fShieldTypeIconX, 1.f);
			bShieldTypeIconDirty |= ImGui::DragFloat("Y##shieldtypeicon", &m_InputEquipWindowDesc.fShieldTypeIconY, 1.f);
			bShieldTypeIconDirty |= ImGui::DragFloat("SizeX##shieldtypeicon", &m_InputEquipWindowDesc.fShieldTypeIconSizeX, 1.f);
			bShieldTypeIconDirty |= ImGui::DragFloat("SizeY##shieldtypeicon", &m_InputEquipWindowDesc.fShieldTypeIconSizeY, 1.f);

			if (bShieldTypeIconDirty && m_pEquipWindowObject)
				m_pEquipWindowObject->Set_ShieldTypeIconRect(m_InputEquipWindowDesc.fShieldTypeIconX, m_InputEquipWindowDesc.fShieldTypeIconY, m_InputEquipWindowDesc.fShieldTypeIconSizeX, m_InputEquipWindowDesc.fShieldTypeIconSizeY);

			ImGui::Text("Equip Window - Armor Type Icon");

			bool bArmorTypeIconDirty = false;
			bArmorTypeIconDirty |= ImGui::DragFloat("X##armortypeicon", &m_InputEquipWindowDesc.fArmorTypeIconX, 1.f);
			bArmorTypeIconDirty |= ImGui::DragFloat("Y##armortypeicon", &m_InputEquipWindowDesc.fArmorTypeIconY, 1.f);
			bArmorTypeIconDirty |= ImGui::DragFloat("SizeX##armortypeicon", &m_InputEquipWindowDesc.fArmorTypeIconSizeX, 1.f);
			bArmorTypeIconDirty |= ImGui::DragFloat("SizeY##armortypeicon", &m_InputEquipWindowDesc.fArmorTypeIconSizeY, 1.f);

			if (bArmorTypeIconDirty && m_pEquipWindowObject)
				m_pEquipWindowObject->Set_ArmorTypeIconRect(m_InputEquipWindowDesc.fArmorTypeIconX, m_InputEquipWindowDesc.fArmorTypeIconY, m_InputEquipWindowDesc.fArmorTypeIconSizeX, m_InputEquipWindowDesc.fArmorTypeIconSizeY);

			ImGui::Text("Equip Window - Slot Icons");

			for (uint32_t i = 0; i < CEquip_Window::SLOT_ICON_COUNT; ++i)
			{
				ImGui::PushID(static_cast<int32_t>(i));
				ImGui::Text("Slot %u", i);

				bool bSlotIconDirty = false;
				bSlotIconDirty |= ImGui::DragFloat("X##slotIcon", &m_InputEquipWindowDesc.fSlotIconX[i], 1.f);
				bSlotIconDirty |= ImGui::DragFloat("Y##slotIcon", &m_InputEquipWindowDesc.fSlotIconY[i], 1.f);
				bSlotIconDirty |= ImGui::DragFloat("SizeX##slotIcon", &m_InputEquipWindowDesc.fSlotIconSizeX[i], 1.f);
				bSlotIconDirty |= ImGui::DragFloat("SizeY##slotIcon", &m_InputEquipWindowDesc.fSlotIconSizeY[i], 1.f);

				if (bSlotIconDirty && m_pEquipWindowObject)
					m_pEquipWindowObject->Set_SlotIconRect(i, m_InputEquipWindowDesc.fSlotIconX[i], m_InputEquipWindowDesc.fSlotIconY[i], m_InputEquipWindowDesc.fSlotIconSizeX[i], m_InputEquipWindowDesc.fSlotIconSizeY[i]);

				ImGui::PopID();
			}

			ImGui::Text("Equip Window - Selection Slot Backgrounds");

			for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
			{
				ImGui::PushID(static_cast<int32_t>(i) + 300);
				ImGui::Text("Slot %u", i);

				bool bSelectionSlotBgDirty = false;
				bSelectionSlotBgDirty |= ImGui::DragFloat("X##selectionSlotBg", &m_InputEquipWindowDesc.fSelectionSlotX[i], 1.f);
				bSelectionSlotBgDirty |= ImGui::DragFloat("Y##selectionSlotBg", &m_InputEquipWindowDesc.fSelectionSlotY[i], 1.f);
				bSelectionSlotBgDirty |= ImGui::DragFloat("SizeX##selectionSlotBg", &m_InputEquipWindowDesc.fSelectionSlotSizeX[i], 1.f);
				bSelectionSlotBgDirty |= ImGui::DragFloat("SizeY##selectionSlotBg", &m_InputEquipWindowDesc.fSelectionSlotSizeY[i], 1.f);

				if (bSelectionSlotBgDirty && m_pEquipWindowObject)
					m_pEquipWindowObject->Set_SelectionSlotRect(i, m_InputEquipWindowDesc.fSelectionSlotX[i], m_InputEquipWindowDesc.fSelectionSlotY[i], m_InputEquipWindowDesc.fSelectionSlotSizeX[i], m_InputEquipWindowDesc.fSelectionSlotSizeY[i]);

				ImGui::PopID();
			}

			if (ImGui::Button("Save##EquipWindow"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_EquipWindow_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputEquipWindowDesc, sizeof(CEquip_Window::EQUIP_WINDOW_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Text("Equip Window - Title Text");

			bool bEquipTitleDirty = false;
			bEquipTitleDirty |= ImGui::DragFloat("X##equiptitle", &m_InputEquipTitleDesc.fX, 1.f);
			bEquipTitleDirty |= ImGui::DragFloat("Y##equiptitle", &m_InputEquipTitleDesc.fY, 1.f);
			bEquipTitleDirty |= ImGui::DragFloat("Scale##equiptitle", &m_InputEquipTitleDesc.fScale, 0.01f);

			if (bEquipTitleDirty && m_pEquipTitleTextObject)
			{
				m_pEquipTitleTextObject->Set_Position(m_InputEquipTitleDesc.fX, m_InputEquipTitleDesc.fY);
				m_pEquipTitleTextObject->Set_Scale(m_InputEquipTitleDesc.fScale);
			}

			if (ImGui::Button("Save##EquipTitle"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_EquipTitle_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputEquipTitleDesc, sizeof(CText::TEXT_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Text("Equip Window - Tooltip Text");

			bool bEquipTooltipDirty = false;
			bEquipTooltipDirty |= ImGui::DragFloat("X##equiptooltip2", &m_InputEquipTooltipDesc.fX, 1.f);
			bEquipTooltipDirty |= ImGui::DragFloat("Y##equiptooltip2", &m_InputEquipTooltipDesc.fY, 1.f);
			bEquipTooltipDirty |= ImGui::DragFloat("Scale##equiptooltip2", &m_InputEquipTooltipDesc.fScale, 0.01f);

			if (bEquipTooltipDirty && m_pEquipTooltipTextObject)
			{
				m_pEquipTooltipTextObject->Set_Position(m_InputEquipTooltipDesc.fX, m_InputEquipTooltipDesc.fY);
				m_pEquipTooltipTextObject->Set_Scale(m_InputEquipTooltipDesc.fScale);
			}

			if (ImGui::Button("Save##EquipTooltip"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_EquipTooltip_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputEquipTooltipDesc, sizeof(CText::TEXT_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Text("Equip Window - Weapon Icon (Slot 0)");

			bool bEquipWeaponIconDirty = false;
			bEquipWeaponIconDirty |= ImGui::DragFloat("X##equipweaponicon", &m_InputEquipWeaponIconDesc.fX, 1.f);
			bEquipWeaponIconDirty |= ImGui::DragFloat("Y##equipweaponicon", &m_InputEquipWeaponIconDesc.fY, 1.f);
			bEquipWeaponIconDirty |= ImGui::DragFloat("SizeX##equipweaponicon", &m_InputEquipWeaponIconDesc.fSizeX, 1.f);
			bEquipWeaponIconDirty |= ImGui::DragFloat("SizeY##equipweaponicon", &m_InputEquipWeaponIconDesc.fSizeY, 1.f);

			if (bEquipWeaponIconDirty && m_pEquipWeaponIconObject)
				m_pEquipWeaponIconObject->Set_Rect(m_InputEquipWeaponIconDesc.fX, m_InputEquipWeaponIconDesc.fY, m_InputEquipWeaponIconDesc.fSizeX, m_InputEquipWeaponIconDesc.fSizeY);

			if (ImGui::Button("Save##EquipWeaponIcon"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_EquipWeaponIcon_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputEquipWeaponIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Text("Equip Window - Shield Icon (Slot 1)");

			bool bEquipShieldIconDirty = false;
			bEquipShieldIconDirty |= ImGui::DragFloat("X##equipshieldicon", &m_InputEquipShieldIconDesc.fX, 1.f);
			bEquipShieldIconDirty |= ImGui::DragFloat("Y##equipshieldicon", &m_InputEquipShieldIconDesc.fY, 1.f);
			bEquipShieldIconDirty |= ImGui::DragFloat("SizeX##equipshieldicon", &m_InputEquipShieldIconDesc.fSizeX, 1.f);
			bEquipShieldIconDirty |= ImGui::DragFloat("SizeY##equipshieldicon", &m_InputEquipShieldIconDesc.fSizeY, 1.f);

			if (bEquipShieldIconDirty && m_pEquipShieldIconObject)
				m_pEquipShieldIconObject->Set_Rect(m_InputEquipShieldIconDesc.fX, m_InputEquipShieldIconDesc.fY, m_InputEquipShieldIconDesc.fSizeX, m_InputEquipShieldIconDesc.fSizeY);

			if (ImGui::Button("Save##EquipShieldIcon"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_EquipShieldIcon_Placements.dat", "wb");
				if (fp)
				{
					fwrite(&m_InputEquipShieldIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
					fclose(fp);
				}
			}

			ImGui::Text("Equip Window - Armor Icons (HD/BD/AM/LG)");

			static const char* s_ArmorIconLabels[4] = { "Head", "Body", "Arm", "Leg" };

			for (uint32_t i = 0; i < 4; ++i)
			{
				ImGui::PushID(static_cast<int32_t>(i) + 100);
				ImGui::Text("%s", s_ArmorIconLabels[i]);

				bool bArmorIconDirty = false;
				bArmorIconDirty |= ImGui::DragFloat("X##armorIcon", &m_InputArmorIconDesc[i].fX, 1.f);
				bArmorIconDirty |= ImGui::DragFloat("Y##armorIcon", &m_InputArmorIconDesc[i].fY, 1.f);
				bArmorIconDirty |= ImGui::DragFloat("SizeX##armorIcon", &m_InputArmorIconDesc[i].fSizeX, 1.f);
				bArmorIconDirty |= ImGui::DragFloat("SizeY##armorIcon", &m_InputArmorIconDesc[i].fSizeY, 1.f);

				if (bArmorIconDirty && m_pArmorIconObjects[i])
					m_pArmorIconObjects[i]->Set_Rect(m_InputArmorIconDesc[i].fX, m_InputArmorIconDesc[i].fY, m_InputArmorIconDesc[i].fSizeX, m_InputArmorIconDesc[i].fSizeY);

				ImGui::PopID();
			}

			if (ImGui::Button("Save##EquipArmorIcon"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_EquipArmorIcon_Placements.dat", "wb");
				if (fp)
				{
					fwrite(m_InputArmorIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 4, fp);
					fclose(fp);
				}
			}

			ImGui::Text("Equip Window - Weapon/Shield Selection List");

			for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
			{
				ImGui::PushID(static_cast<int32_t>(i) + 200);
				ImGui::Text("Slot %d", i);

				bool bSelectionIconDirty = false;
				bSelectionIconDirty |= ImGui::DragFloat("IconX##selection", &m_InputEquipSelectionIconDesc[i].fX, 1.f);
				bSelectionIconDirty |= ImGui::DragFloat("IconY##selection", &m_InputEquipSelectionIconDesc[i].fY, 1.f);
				bSelectionIconDirty |= ImGui::DragFloat("IconSizeX##selection", &m_InputEquipSelectionIconDesc[i].fSizeX, 1.f);
				bSelectionIconDirty |= ImGui::DragFloat("IconSizeY##selection", &m_InputEquipSelectionIconDesc[i].fSizeY, 1.f);

				if (bSelectionIconDirty && m_pEquipSelectionIconObjects[i])
					m_pEquipSelectionIconObjects[i]->Set_Rect(m_InputEquipSelectionIconDesc[i].fX, m_InputEquipSelectionIconDesc[i].fY, m_InputEquipSelectionIconDesc[i].fSizeX, m_InputEquipSelectionIconDesc[i].fSizeY);

				bool bSelectionTextDirty = false;
				bSelectionTextDirty |= ImGui::DragFloat("TextX##selection", &m_InputEquipSelectionTextDesc[i].fX, 1.f);
				bSelectionTextDirty |= ImGui::DragFloat("TextY##selection", &m_InputEquipSelectionTextDesc[i].fY, 1.f);

				if (bSelectionTextDirty && m_pEquipSelectionTextObjects[i])
					m_pEquipSelectionTextObjects[i]->Set_Position(m_InputEquipSelectionTextDesc[i].fX, m_InputEquipSelectionTextDesc[i].fY);

				ImGui::PopID();
			}

			if (ImGui::Button("Save##EquipSelection"))
			{
				CreateDirectoryA("../Bin/Data", nullptr);

				FILE* fp = nullptr;
				fopen_s(&fp, "../Bin/Data/HUD_EquipSelectionIcon_Placements.dat", "wb");
				if (fp)
				{
					fwrite(m_InputEquipSelectionIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), CEquip_Window::SELECTION_SLOT_COUNT, fp);
					fclose(fp);
				}

				fopen_s(&fp, "../Bin/Data/HUD_EquipSelectionText_Placements.dat", "wb");
				if (fp)
				{
					fwrite(m_InputEquipSelectionTextDesc, sizeof(CText::TEXT_DESC), CEquip_Window::SELECTION_SLOT_COUNT, fp);
					fclose(fp);
				}
			}

			ImGui::EndTabItem();
		}

		ImGui::EndTabBar();
	}

	ImGui::End();
}

void CLevel_Tool::Apply_Transform(shared_ptr<CHollow> pHollow, const CHollow::HOLLOW_DESC& desc)
{
	auto pTransform = pHollow->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CAsylum_Demon> pAsylumDemon, const CAsylum_Demon::ASYLUMDEMON_DESC& desc)
{
	auto pTransform = pAsylumDemon->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CBreakable_Floor> pBreakableFloor, const CBreakable_Floor::BREAKABLEFLOOR_DESC& desc)
{
	auto pTransform = pBreakableFloor->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CBreakable_Wall> pBreakableWall, const CBreakable_Wall::BREAKABLEWALL_DESC& desc)
{
	auto pTransform = pBreakableWall->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CBreakable_Balcony> pBreakableBalcony, const CBreakable_Balcony::BREAKABLEBALCONY_DESC& desc)
{
	auto pTransform = pBreakableBalcony->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CBonfire> pBonfire, const CBonfire::BONFIRE_DESC& desc)
{
	auto pTransform = pBonfire->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CTorch> pTorch, const CTorch::TORCH_DESC& desc)
{
	/* 빌보드 이펙트는 오너(토치) 위치를 추종하므로 위치만 옮기면 된다. 색상은 즉시 반영. */
	auto pTransform = pTorch->Get_Transform();
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));

	pTorch->Set_Color(desc.vColor);
}

void CLevel_Tool::Apply_Transform(shared_ptr<CWrecking_Ball> pWreckingBall, const CWrecking_Ball::WRECKINGBALL_DESC& desc)
{
	auto pTransform = pWreckingBall->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CLadder> pLadder, const CLadder::LADDER_DESC& desc)
{
	auto pTransform = pLadder->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CCell_Gate> pCellGate, const CCell_Gate::CELLGATE_DESC& desc)
{
	pCellGate->Apply_Transform(desc);
}

void CLevel_Tool::Apply_Transform(shared_ptr<CBig_Gate> pBigGate, const CBig_Gate::BIGGATE_DESC& desc)
{
	pBigGate->Apply_Transform(desc);
}

void CLevel_Tool::Apply_Transform(shared_ptr<CShutter_Gate> pShutterGate, const CShutter_Gate::SHUTTERGATE_DESC& desc)
{
	pShutterGate->Apply_Transform(desc);
}

void CLevel_Tool::Apply_Transform(shared_ptr<CStone_Gate> pStoneGate, const CStone_Gate::STONEGATE_DESC& desc)
{
	pStoneGate->Apply_Transform(desc);
}

void CLevel_Tool::Apply_Transform(shared_ptr<CElite_Knight> pEliteKnight, const CElite_Knight::ELITEKNIGHT_DESC& desc)
{
	auto pTransform = pEliteKnight->Get_Transform();
	pTransform->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	pTransform->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	pTransform->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CLevel_Tool::Apply_Transform(shared_ptr<CItem> pItem, const CItem::ITEM_DESC& desc)
{
	pItem->Get_Transform()->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
	pItem->Set_Color(desc.vColor);
}

void CLevel_Tool::Render_Panel_Atlas_Picker()
{
	ImGui::Begin("Atlas UV Picker", nullptr, ImGuiWindowFlags_NoMove);

	static const char* atlasNames[] = { "Menu03", "Menu04", "Menu04_2", "Menu07_1", "Menu08", "Menu11", "Menu12", "Menu21", "Icon00", "Icon20" };
	static const tchar_t* atlasPaths[] = {
		TEXT("../Bin/Resources/Textures/UI/Menu03.dds"),
		TEXT("../Bin/Resources/Textures/UI/Menu04.dds"),
		TEXT("../Bin/Resources/Textures/UI/Menu04_2.dds"),
		TEXT("../Bin/Resources/Textures/UI/Menu07_1.dds"),
		TEXT("../Bin/Resources/Textures/UI/Menu08.dds"),
		TEXT("../Bin/Resources/Textures/UI/Menu11.dds"),
		TEXT("../Bin/Resources/Textures/UI/Menu12.dds"),
		TEXT("../Bin/Resources/Textures/UI/Menu21.dds"),
		TEXT("../Bin/Resources/Textures/UI/Icon00.dds"),
		TEXT("../Bin/Resources/Textures/UI/Icon20.dds"),
	};

	ImGui::Combo("Atlas", &m_iSelectedAtlas, atlasNames, IM_ARRAYSIZE(atlasNames));
	ImGui::SameLine();
	if (ImGui::Button("Load"))
		Load_Atlas_Preview(atlasPaths[m_iSelectedAtlas]);

	if (!m_pAtlasPreviewTexture)
	{
		ImGui::Text("Pick an atlas, then click Load.");
		ImGui::End();
		return;
	}

	ImGui::TextDisabled("Drag on the image below to select a UV rect.");

	ImGui::Text("%u x %u", m_iAtlasTexWidth, m_iAtlasTexHeight);

	f32_t fDisplayWidth = 640.f;
	f32_t fDisplayHeight = fDisplayWidth * (static_cast<f32_t>(m_iAtlasTexHeight) / m_iAtlasTexWidth);

	ImVec2 vImagePos = ImGui::GetCursorScreenPos();
	ImGui::Image((ImTextureID)(intptr_t)m_pAtlasPreviewTexture->Get_SRV().Get(), ImVec2(fDisplayWidth, fDisplayHeight));

	bool_t isHover = ImGui::IsItemHovered();
	ImVec2 vMouse = ImGui::GetMousePos();
	float2_t vLocal = { vMouse.x - vImagePos.x, vMouse.y - vImagePos.y };
	vLocal.x = max(0.f, min(vLocal.x, fDisplayWidth));
	vLocal.y = max(0.f, min(vLocal.y, fDisplayHeight));

	if (isHover && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
	{
		m_isAtlasDragging = true;
		m_vAtlasDragStart = vLocal;
	}

	if (m_isAtlasDragging)
	{
		float2_t vMin = { min(m_vAtlasDragStart.x, vLocal.x), min(m_vAtlasDragStart.y, vLocal.y) };
		float2_t vMax = { max(m_vAtlasDragStart.x, vLocal.x), max(m_vAtlasDragStart.y, vLocal.y) };

		ImGui::GetWindowDrawList()->AddRect(
			ImVec2(vImagePos.x + vMin.x, vImagePos.y + vMin.y),
			ImVec2(vImagePos.x + vMax.x, vImagePos.y + vMax.y),
			IM_COL32(255, 255, 0, 255), 0.f, 0, 2.f);

		if (ImGui::IsMouseReleased(ImGuiMouseButton_Left))
		{
			m_isAtlasDragging = false;
			m_vPickedUVMin = { vMin.x / fDisplayWidth, vMin.y / fDisplayHeight };
			m_vPickedUVMax = { vMax.x / fDisplayWidth, vMax.y / fDisplayHeight };
		}
	}
	else if (m_vPickedUVMax.x > m_vPickedUVMin.x && m_vPickedUVMax.y > m_vPickedUVMin.y)
	{
		ImGui::GetWindowDrawList()->AddRect(
			ImVec2(vImagePos.x + m_vPickedUVMin.x * fDisplayWidth, vImagePos.y + m_vPickedUVMin.y * fDisplayHeight),
			ImVec2(vImagePos.x + m_vPickedUVMax.x * fDisplayWidth, vImagePos.y + m_vPickedUVMax.y * fDisplayHeight),
			IM_COL32(0, 255, 0, 255), 0.f, 0, 2.f);
	}

	ImGui::Separator();
	ImGui::Text("UV Offset : (%.4f, %.4f)", m_vPickedUVMin.x, m_vPickedUVMin.y);
	ImGui::Text("UV Scale  : (%.4f, %.4f)", m_vPickedUVMax.x - m_vPickedUVMin.x, m_vPickedUVMax.y - m_vPickedUVMin.y);
	ImGui::Text("Pixel Rect: (%.0f, %.0f) - (%.0f, %.0f)",
		m_vPickedUVMin.x * m_iAtlasTexWidth, m_vPickedUVMin.y * m_iAtlasTexHeight,
		m_vPickedUVMax.x * m_iAtlasTexWidth, m_vPickedUVMax.y * m_iAtlasTexHeight);

	if (ImGui::Button("Copy as C++"))
	{
		char szBuf[256] = {};
		sprintf_s(szBuf, "Desc.vUVOffset = { %.4ff, %.4ff };\nDesc.vUVScale  = { %.4ff, %.4ff };",
			m_vPickedUVMin.x, m_vPickedUVMin.y,
			m_vPickedUVMax.x - m_vPickedUVMin.x, m_vPickedUVMax.y - m_vPickedUVMin.y);
		ImGui::SetClipboardText(szBuf);
	}

	ImGui::End();
}

HRESULT CLevel_Tool::Load_Atlas_Preview(const tchar_t* pFilePath)
{
	m_pAtlasPreviewTexture = CTexture::Create(m_pDevice, m_pContext, pFilePath, 1);

	if (!m_pAtlasPreviewTexture)
		return E_FAIL;

	ComPtr<ID3D11ShaderResourceView> pSRV = m_pAtlasPreviewTexture->Get_SRV();

	ComPtr<ID3D11Resource> pResource;
	pSRV->GetResource(&pResource);

	ComPtr<ID3D11Texture2D> pTexture2D;
	if (FAILED(pResource.As(&pTexture2D)))
		return E_FAIL;

	D3D11_TEXTURE2D_DESC Desc{};
	pTexture2D->GetDesc(&Desc);

	m_iAtlasTexWidth = Desc.Width;
	m_iAtlasTexHeight = Desc.Height;

	m_vPickedUVMin = m_vPickedUVMax = {};

	return S_OK;
}

void CLevel_Tool::Free()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}