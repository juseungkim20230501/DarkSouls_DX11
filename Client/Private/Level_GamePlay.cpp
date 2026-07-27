#include "Level_GamePlay.h"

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

#include "Camera_Player.h"
#include "Camera_Free.h"

#include "Hollow.h"

#include "Asylum_Demon.h"

#include "HUD_Equip.h"
#include "HUD_Gauge.h"
#include "HUD_Boss_Gauge.h"
#include "HUD_LockOn_Reticle.h"
#include "HUD_Icon.h"
#include "HUD_Interact.h"
#include "HUD_Gain.h"
#include "HUD_Title.h"
#include "HUD_Fade.h"
#include "HUD_Slot_Icon.h"
#include "Menu.h"
#include "Equip_Window.h"
#include "Text.h"

#include "GameInstance.h"
#include "Collision.h"

CLevel_GamePlay::CLevel_GamePlay(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CLevel { pDevice, pContext }
{
}

CLevel_GamePlay::~CLevel_GamePlay()
{
}

HRESULT CLevel_GamePlay::Initialize()
{
	if (FAILED(__super::Initialize()))
		return E_FAIL;

	if (FAILED(Ready_Lights()))
		return E_FAIL;

	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_Map"))))
		return E_FAIL;

	const float4x4_t* pPlayerWorldMatrix = nullptr;
	if (FAILED(Ready_Layer_Player(TEXT("Layer_Player"), &pPlayerWorldMatrix)))
		return E_FAIL;

	if (FAILED(Ready_Layer_Object(TEXT("Layer_Object"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"), pPlayerWorldMatrix)))
		return E_FAIL;

	if (m_pPlayer && m_pCamera)
		m_pPlayer->Set_Camera(m_pCamera);

	if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Boss(TEXT("Layer_Boss"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_UI(TEXT("Layer_UI"))))
		return E_FAIL;

	CGameInstance::Get().Set_CursorLock(true);
	CGameInstance::Get().Play_BGM(TEXT("BGM_Wind"), 0.3f);

	/* 검은 화면 페이드인 오버레이 (UI 최상단). 페이드가 끝나면 지역명 타이틀 표시 */
	CHUD_Fade::HUD_FADE_DESC FadeDesc{};
	FadeDesc.fX = 640.f;
	FadeDesc.fY = 360.f;
	FadeDesc.fSizeX = 1280.f;
	FadeDesc.fSizeY = 720.f;

	shared_ptr<CGameObject> pFadeObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Fade"),
		ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_UI"), &FadeDesc, &pFadeObj)))
		return E_FAIL;

	if (auto pFade = dynamic_pointer_cast<CHUD_Fade>(pFadeObj))
	{
		auto pTitle = m_pTitle;
		pFade->Set_OnComplete([pTitle]() { if (pTitle) pTitle->Start_Fade(); });
	}

	return S_OK;
}

void CLevel_GamePlay::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);
}

HRESULT CLevel_GamePlay::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

#ifdef _DEBUG
	SetWindowText(g_hWnd, TEXT("Level GamePlay"));
#endif

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Lights()
{
	LIGHT_DESC			LightDesc{};
	LightDesc.eType = LIGHT::DIRECTIONAL;
	LightDesc.vDirection = float4_t(1.f, -1.f, 1.f, 0.f);
	LightDesc.vDiffuse = float4_t(0.7f, 0.7f, 0.7f, 1.f);
	LightDesc.vAmbient = float4_t(0.3f, 0.3f, 0.3f, 1.f);
	LightDesc.vSpecular = float4_t(1.f, 1.f, 1.f, 1.f);

	if (FAILED(CGameInstance::Get().Add_Light(LightDesc)))
		return E_FAIL;

	ZeroMemory(&LightDesc, sizeof(LIGHT_DESC));

	LightDesc.eType = LIGHT::POINT;
	LightDesc.vPosition = float4_t(0.f, 0.f, 0.f, 1.f);
	LightDesc.vDiffuse = float4_t(1.f, 1.f, 1.f, 1.f);
	LightDesc.vAmbient = float4_t(0.f, 0.f, 0.f, 0.f);
	LightDesc.vSpecular = float4_t(1.f, 1.f, 1.f, 1.f);
	LightDesc.fRange = 10.f;

	if (FAILED(CGameInstance::Get().Add_Light(LightDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Camera(const wstring_t& strLayerTag, const float4x4_t* pPlayerWorldMatrix)
{
	CCamera_Player::CAMERA_PLAYER_DESC CameraDesc{};
	CameraDesc.vEye = float3_t(0.f, 3.f, -5.f);
	CameraDesc.vAt = float3_t(0.f, 1.f, 0.f);
	CameraDesc.fFovY = 50.f;
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 4000.f;
	CameraDesc.fRotationPerSec = 90.f;
	CameraDesc.fMouseSensor = 0.1f;
	CameraDesc.pPlayerWorldMatrix = pPlayerWorldMatrix;
	CameraDesc.pLockOnPoint = m_pPlayer ? m_pPlayer->Get_LockOnPointPtr() : nullptr;
	CameraDesc.fDistance = 3.f;
	CameraDesc.fHeight = 1.5f;
	CameraDesc.pCollisionCom = m_pCollision;


	shared_ptr<CGameObject> pCameraObject;

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Camera_Player"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &CameraDesc, &pCameraObject)))
		return E_FAIL;

	m_pCamera = dynamic_pointer_cast<CCamera_Player>(pCameraObject);

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Player(const wstring_t& strLayerTag, const float4x4_t** ppOutPlayerWorldMatrix)
{
	m_pCollision = dynamic_pointer_cast<CCollision>(
		CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collision"), nullptr));
	if (!m_pCollision)
		return E_FAIL;

	shared_ptr<CGameObject> pPlayerObject;

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Player"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, nullptr, &pPlayerObject)))
		return E_FAIL;

	m_pPlayer = dynamic_pointer_cast<CPlayer>(pPlayerObject);

	if (m_pCollision)
		m_pPlayer->Set_CollisionCom(m_pCollision);

	*ppOutPlayerWorldMatrix = pPlayerObject->Get_Transform()->Get_WorldMatrixPtr();
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_BackGround(const wstring_t& strLayerTag)
{
	CMap::MAP_DESC MapDesc{};

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0000B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0001B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0005B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0010B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0015B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0020B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0030B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0035B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0040B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0041B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0045B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0046B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0050B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0060B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0061B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0062B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0070B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0080B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0090B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0100B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0110B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0120B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0130B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0140B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0150B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0160B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0200B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0201B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0210B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0300B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0301B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0310B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m0320B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m5000B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m5001B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m5010B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m5100B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m5101B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m5200B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m5201B1A18");
	MapDesc.isBlend = true;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;
	MapDesc.isBlend = false;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m9000B1A18");
	MapDesc.isPriorityBackground = true;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;
	MapDesc.isPriorityBackground = false;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m9100B1A18");
	MapDesc.isPriorityBackground = true;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;
	MapDesc.isPriorityBackground = false;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m9999B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Monster(const wstring_t& strLayerTag)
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
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Hollow"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp);
			return E_FAIL;
		}

		auto pHollow = dynamic_pointer_cast<CHollow>(pObj);
		if (m_pCollision)
			pHollow->Set_CollisionCom(m_pCollision);
		if (m_pPlayer)
			pHollow->Set_TargetTransformCom(m_pPlayer->Get_Transform());
	}

	fclose(fp);
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Boss(const wstring_t& strLayerTag)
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

		desc.fRotationPerSec = 180.f;

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Asylum_Demon"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp);
			return E_FAIL;
		}

		auto pBoss = dynamic_pointer_cast<CAsylum_Demon>(pObj);
		if (m_pCollision)
			pBoss->Set_CollisionCom(m_pCollision);
		if (m_pPlayer)
			pBoss->Set_TargetTransformCom(m_pPlayer->Get_Transform());
		if (m_pCamera)
			pBoss->Set_Camera(m_pCamera);

		m_pBoss = pBoss;
	}

	fclose(fp);
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Object(const wstring_t& strLayerTag)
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Floor"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp);
			return E_FAIL;
		}

		if (m_pCollision)
			dynamic_pointer_cast<CBreakable_Floor>(pObj)->Set_CollisionTarget(m_pCollision);
	}

	fclose(fp);

	//FILE* fp2 = nullptr;
	//fopen_s(&fp2, "../Bin/Data/Breakable_Wall_Placements.dat", "rb");
	//if (!fp2)
	//	return S_OK;

	//uint32_t iWallCount = 0;
	//fread(&iWallCount, sizeof(uint32_t), 1, fp2);

	//for (uint32_t i = 0; i < iWallCount; ++i)
	//{
	//	CBreakable_Wall::BREAKABLEWALL_DESC desc{};
	//	fread(&desc, sizeof(CBreakable_Wall::BREAKABLEWALL_DESC), 1, fp2);

	//	shared_ptr<CGameObject> pObj;
	//	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Wall"),
	//		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
	//	{
	//		fclose(fp2);
	//		return E_FAIL;
	//	}

	//	if (m_pCollision)
	//		dynamic_pointer_cast<CBreakable_Wall>(pObj)->Set_CollisionTarget(m_pCollision);
	//}

	//fclose(fp2);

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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Balcony"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp2_1);
			return E_FAIL;
		}

		if (m_pCollision)
			dynamic_pointer_cast<CBreakable_Balcony>(pObj)->Set_CollisionTarget(m_pCollision);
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Bonfire"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp3);
			return E_FAIL;
		}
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Wrecking_Ball"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp4);
			return E_FAIL;
		}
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Ladder"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp5);
			return E_FAIL;
		}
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Cell_Gate"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp6);
			return E_FAIL;
		}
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Big_Gate"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp7);
			return E_FAIL;
		}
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
		CBig_Gate::BIGGATE_DESC desc{};
		fread(&desc, sizeof(CShutter_Gate::SHUTTERGATE_DESC), 1, fp8);

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Shutter_Gate"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp8);
			return E_FAIL;
		}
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Stone_Gate"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp8_1);
			return E_FAIL;
		}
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Elite_Knight"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp9);
			return E_FAIL;
		}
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Item"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp10);
			return E_FAIL;
		}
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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Torch"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp11);
			return E_FAIL;
		}
	}

	fclose(fp11);

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_UI(const wstring_t& strLayerTag)
{
	CHUD_Equip::HUD_EQUIP_DESC Desc{};

	FILE* fp = nullptr;
	fopen_s(&fp, "../Bin/Data/HUD_Equip_Placements.dat", "rb");
	if (fp)
	{
		fread(&Desc, sizeof(CHUD_Equip::HUD_EQUIP_DESC), 1, fp);
		fclose(fp);
	}

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Equip"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &Desc)))
		return E_FAIL;

	CHUD_Gauge::HUD_GAUGE_DESC HPGaugeDesc{};
	fopen_s(&fp, "../Bin/Data/HUD_HPGauge_Placements.dat", "rb");
	if (fp)
	{
		fread(&HPGaugeDesc, sizeof(CHUD_Gauge::HUD_GAUGE_DESC), 1, fp);
		fclose(fp);
	}
	/* Fill Rect가 없는 구버전 .dat 폴백: 프레임과 동일하게 맞춤 */
	if (HPGaugeDesc.fFillSizeX < 2.f)
	{
		HPGaugeDesc.fFillX = HPGaugeDesc.fX;
		HPGaugeDesc.fFillY = HPGaugeDesc.fY;
		HPGaugeDesc.fFillSizeX = HPGaugeDesc.fSizeX;
		HPGaugeDesc.fFillSizeY = HPGaugeDesc.fSizeY;
	}

	shared_ptr<CGameObject> pHPGaugeObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gauge"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &HPGaugeDesc, &pHPGaugeObj)))
		return E_FAIL;

	if (m_pPlayer)
		m_pPlayer->Set_HPGauge(dynamic_pointer_cast<CHUD_Gauge>(pHPGaugeObj));

	CHUD_Gauge::HUD_GAUGE_DESC StaminaGaugeDesc{};
	fopen_s(&fp, "../Bin/Data/HUD_StaminaGauge_Placements.dat", "rb");
	if (fp)
	{
		fread(&StaminaGaugeDesc, sizeof(CHUD_Gauge::HUD_GAUGE_DESC), 1, fp);
		fclose(fp);
	}
	/* Fill Rect가 없는 구버전 .dat 폴백: 프레임과 동일하게 맞춤 */
	if (StaminaGaugeDesc.fFillSizeX < 2.f)
	{
		StaminaGaugeDesc.fFillX = StaminaGaugeDesc.fX;
		StaminaGaugeDesc.fFillY = StaminaGaugeDesc.fY;
		StaminaGaugeDesc.fFillSizeX = StaminaGaugeDesc.fSizeX;
		StaminaGaugeDesc.fFillSizeY = StaminaGaugeDesc.fSizeY;
	}

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gauge"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &StaminaGaugeDesc)))
		return E_FAIL;

	/* 보스 HP 게이지: 위치/크기는 임시값 — 실제 화면에서 눈으로 보고 조정 필요 */
	CHUD_Boss_Gauge::HUD_BOSS_GAUGE_DESC BossGaugeDesc{};
	BossGaugeDesc.fSizeX = 600.f;
	BossGaugeDesc.fSizeY = 24.f;
	BossGaugeDesc.fX = 640.f;
	BossGaugeDesc.fY = 60.f;
	BossGaugeDesc.vUVOffset = { 0.0141f, 0.8438f };
	BossGaugeDesc.vUVScale  = { 0.6141f, 0.0500f };
	BossGaugeDesc.vFillUVOffset = { 0.0047f, 0.4750f };
	BossGaugeDesc.vFillUVScale  = { 0.0609f, 0.0250f };
	BossGaugeDesc.fNameX = 350.f;
	BossGaugeDesc.fNameY = 34.f;
	BossGaugeDesc.fFillX = 640.f;
	BossGaugeDesc.fFillY = 60.f;
	BossGaugeDesc.fFillSizeX = 600.f;
	BossGaugeDesc.fFillSizeY = 24.f;

	fopen_s(&fp, "../Bin/Data/HUD_BossGauge_Placements.dat", "rb");
	if (fp)
	{
		fread(&BossGaugeDesc, sizeof(CHUD_Boss_Gauge::HUD_BOSS_GAUGE_DESC), 1, fp);
		fclose(fp);
	}

	shared_ptr<CGameObject> pBossGaugeObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Boss_Gauge"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &BossGaugeDesc, &pBossGaugeObj)))
		return E_FAIL;

	if (m_pBoss)
	{
		auto pBossGauge = dynamic_pointer_cast<CHUD_Boss_Gauge>(pBossGaugeObj);
		pBossGauge->Set_Name(TEXT("수용소의 데몬"));
		m_pBoss->Set_HPGauge(pBossGauge);
	}

	/* 락온 표식: 위치/크기는 임시값 — 실제 화면에서 눈으로 보고 조정 필요 */
	CHUD_LockOn_Reticle::HUD_LOCKON_RETICLE_DESC ReticleDesc{};
	ReticleDesc.fSizeX = 80.f;
	ReticleDesc.fSizeY = 80.f;
	ReticleDesc.fX = 0.f;
	ReticleDesc.fY = 0.f;
	ReticleDesc.vUVOffset = { 0.2864f, 0.1219f };
	ReticleDesc.vUVScale  = { 0.0777f, 0.1531f };

	fopen_s(&fp, "../Bin/Data/HUD_LockOnReticle_Placements.dat", "rb");
	if (fp)
	{
		fread(&ReticleDesc, sizeof(CHUD_LockOn_Reticle::HUD_LOCKON_RETICLE_DESC), 1, fp);
		fclose(fp);
	}

	shared_ptr<CGameObject> pReticleObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_LockOn_Reticle"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &ReticleDesc, &pReticleObj)))
		return E_FAIL;

	if (m_pPlayer)
		m_pPlayer->Set_LockOnReticle(dynamic_pointer_cast<CHUD_LockOn_Reticle>(pReticleObj));

	CHUD_Icon::HUD_ICON_DESC IconDesc{};
	fopen_s(&fp, "../Bin/Data/HUD_Icon_Placements.dat", "rb");
	if (fp)
	{
		fread(&IconDesc, sizeof(CHUD_Icon::HUD_ICON_DESC), 1, fp);
		fclose(fp);
	}

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Icon"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &IconDesc)))
		return E_FAIL;

	CHUD_Interact::HUD_INTERACT_DESC InteractDesc{};
	InteractDesc.fSizeX = 300.f;
	InteractDesc.fSizeY = 50.f;
	InteractDesc.fX = 640.f;
	InteractDesc.fY = 550.f;
	InteractDesc.vUVOffset = { 0.3969f, 0.5938f };
	InteractDesc.vUVScale  = { 0.6031f, 0.1047f };

	fopen_s(&fp, "../Bin/Data/HUD_Interact_Placements.dat", "rb");
	if (fp)
	{
		fread(&InteractDesc, sizeof(CHUD_Interact::HUD_INTERACT_DESC), 1, fp);
		fclose(fp);
	}

	shared_ptr<CGameObject> pInteractObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Interact"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &InteractDesc, &pInteractObj)))
		return E_FAIL;

	if (m_pPlayer)
		m_pPlayer->Set_InteractHUD(dynamic_pointer_cast<CHUD_Interact>(pInteractObj));

	CHUD_Gain::HUD_GAIN_DESC GainDesc{};
	GainDesc.fSizeX = 320.f;
	GainDesc.fSizeY = 70.f;
	GainDesc.fX = 640.f;
	GainDesc.fY = 120.f;
	GainDesc.vUVOffset = { 0.3969f, 0.5938f };
	GainDesc.vUVScale  = { 0.6031f, 0.1047f };
	GainDesc.fIconX = 516.f;
	GainDesc.fIconY = 120.f;
	GainDesc.fIconSize = 48.f;
	GainDesc.fNameX = 548.f;
	GainDesc.fNameY = 110.f;
	GainDesc.fCountX = 548.f;
	GainDesc.fCountY = 132.f;

	fopen_s(&fp, "../Bin/Data/HUD_Gain_Placements.dat", "rb");
	if (fp)
	{
		fread(&GainDesc, sizeof(CHUD_Gain::HUD_GAIN_DESC), 1, fp);
		fclose(fp);
	}

	shared_ptr<CGameObject> pGainObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Gain"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &GainDesc, &pGainObj)))
		return E_FAIL;

	if (m_pPlayer)
		m_pPlayer->Set_GainHUD(dynamic_pointer_cast<CHUD_Gain>(pGainObj));

	/* 지역명 타이틀: 게임플레이 진입과 동시에 표시했다가 서서히 사라진다 */
	CHUD_Title::HUD_TITLE_DESC TitleDesc{};
	TitleDesc.fSizeX = 500.f;
	TitleDesc.fSizeY = 120.f;
	TitleDesc.fX = 640.f;
	TitleDesc.fY = 250.f;
	TitleDesc.vUVOffset = { 0.f, 0.f };
	TitleDesc.vUVScale  = { 1.f, 1.f };

	fopen_s(&fp, "../Bin/Data/HUD_Title_Placements.dat", "rb");
	if (fp)
	{
		fread(&TitleDesc, sizeof(CHUD_Title::HUD_TITLE_DESC), 1, fp);
		fclose(fp);
	}

	shared_ptr<CGameObject> pTitleObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Title"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &TitleDesc, &pTitleObj)))
		return E_FAIL;

	/* 타이틀은 숨겨두고, 화면 페이드인이 끝나면 표시한다 (페이드 오버레이는 Initialize 끝에서 생성) */
	m_pTitle = dynamic_pointer_cast<CHUD_Title>(pTitleObj);

	/* Equip slot icons: left=shield, bottom=potion, right=weapon (top slot unused for now) */
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC WeaponIconDesc{};
	WeaponIconDesc.fSizeX = 50.f;
	WeaponIconDesc.fSizeY = 50.f;
	WeaponIconDesc.fX = 380.f;
	WeaponIconDesc.fY = 690.f;

	fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Weapon_Placements.dat", "rb");
	if (fp)
	{
		fread(&WeaponIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		fclose(fp);
	}

	shared_ptr<CGameObject> pObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &WeaponIconDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CHUD_Slot_Icon> pWeaponSlotIcon = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);

	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC ShieldIconDesc{};
	ShieldIconDesc.fSizeX = 50.f;
	ShieldIconDesc.fSizeY = 50.f;
	ShieldIconDesc.fX = 190.f;
	ShieldIconDesc.fY = 690.f;

	fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Shield_Placements.dat", "rb");
	if (fp)
	{
		fread(&ShieldIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &ShieldIconDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CHUD_Slot_Icon> pShieldSlotIcon = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);

	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC PotionIconDesc{};
	PotionIconDesc.fSizeX = 50.f;
	PotionIconDesc.fSizeY = 50.f;
	PotionIconDesc.fX = 285.f;
	PotionIconDesc.fY = 750.f;

	fopen_s(&fp, "../Bin/Data/HUD_SlotIcon_Potion_Placements.dat", "rb");
	if (fp)
	{
		fread(&PotionIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &PotionIconDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CHUD_Slot_Icon> pPotionSlotIcon = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);

	if (m_pPlayer)
		m_pPlayer->Set_EquipIcons(pWeaponSlotIcon, pShieldSlotIcon, pPotionSlotIcon);

	CMenu::MENU_DESC MenuDesc{};
	MenuDesc.fSizeX = 500.f;
	MenuDesc.fSizeY = 375.f;
	MenuDesc.fX = 640.f;
	MenuDesc.fY = 360.f;
	MenuDesc.vUVOffset = { 0.1437f, 0.4750f };
	MenuDesc.vUVScale  = { 0.3391f, 0.2531f };
	MenuDesc.fInvenIconX = 470.f;
	MenuDesc.fInvenIconY = 210.f;
	MenuDesc.fInvenIconSizeX = 60.f;
	MenuDesc.fInvenIconSizeY = 60.f;
	MenuDesc.fEquipIconX = 550.f;
	MenuDesc.fEquipIconY = 210.f;
	MenuDesc.fEquipIconSizeX = 60.f;
	MenuDesc.fEquipIconSizeY = 60.f;

	fopen_s(&fp, "../Bin/Data/HUD_Menu_Placements.dat", "rb");
	if (fp)
	{
		fread(&MenuDesc, sizeof(CMenu::MENU_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Menu"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MenuDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CMenu> pMenuObj = dynamic_pointer_cast<CMenu>(pObj);
	if (pMenuObj)
		pMenuObj->Set_Visible(false);

	if (m_pPlayer)
		m_pPlayer->Set_MenuObject(pMenuObj);

	CText::TEXT_DESC MenuTooltipDesc{};
	MenuTooltipDesc.fSizeX = 1.f;
	MenuTooltipDesc.fSizeY = 1.f;
	MenuTooltipDesc.fX = 470.f;
	MenuTooltipDesc.fY = 270.f;
	MenuTooltipDesc.fScale = 0.6f;

	fopen_s(&fp, "../Bin/Data/HUD_MenuTooltip_Placements.dat", "rb");
	if (fp)
	{
		fread(&MenuTooltipDesc, sizeof(CText::TEXT_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MenuTooltipDesc, &pObj)))
		return E_FAIL;

	if (pMenuObj)
		pMenuObj->Set_TooltipText(dynamic_pointer_cast<CText>(pObj));

	/* Equip window frame: added before its contents so it renders behind them */
	CEquip_Window::EQUIP_WINDOW_DESC EquipWindowDesc{};
	EquipWindowDesc.fX = 640.f;
	EquipWindowDesc.fY = 380.f;
	EquipWindowDesc.fSizeX = 380.f;
	EquipWindowDesc.fSizeY = 420.f;
	EquipWindowDesc.vUVOffset = { 0.4594f, 0.0000f };
	EquipWindowDesc.vUVScale  = { 0.5406f, 0.5953f };
	EquipWindowDesc.fIconX = 640.f;
	EquipWindowDesc.fIconY = 210.f;
	EquipWindowDesc.fIconSizeX = 60.f;
	EquipWindowDesc.fIconSizeY = 122.f;
	EquipWindowDesc.fWeaponTypeIconX = 560.f;
	EquipWindowDesc.fWeaponTypeIconY = 250.f;
	EquipWindowDesc.fWeaponTypeIconSizeX = 50.f;
	EquipWindowDesc.fWeaponTypeIconSizeY = 47.f;
	EquipWindowDesc.fShieldTypeIconX = 640.f;
	EquipWindowDesc.fShieldTypeIconY = 250.f;
	EquipWindowDesc.fShieldTypeIconSizeX = 48.f;
	EquipWindowDesc.fShieldTypeIconSizeY = 49.f;
	EquipWindowDesc.fArmorTypeIconX = 720.f;
	EquipWindowDesc.fArmorTypeIconY = 250.f;
	EquipWindowDesc.fArmorTypeIconSizeX = 48.f;
	EquipWindowDesc.fArmorTypeIconSizeY = 50.f;
	{
		constexpr f32_t fSlotIconPosX[CEquip_Window::SLOT_ICON_COUNT] = { 520.f, 640.f, 760.f, 520.f, 640.f, 760.f };
		constexpr f32_t fSlotIconPosY[CEquip_Window::SLOT_ICON_COUNT] = { 320.f, 320.f, 320.f, 410.f, 410.f, 410.f };

		for (uint32_t i = 0; i < CEquip_Window::SLOT_ICON_COUNT; ++i)
		{
			EquipWindowDesc.fSlotIconX[i] = fSlotIconPosX[i];
			EquipWindowDesc.fSlotIconY[i] = fSlotIconPosY[i];
			EquipWindowDesc.fSlotIconSizeX[i] = 60.f;
			EquipWindowDesc.fSlotIconSizeY[i] = 70.f;
		}

		/* 오른쪽 선택 목록: 아이템 아이콘과 같은 자리에 슬롯 배경을 먼저 깔아줌 */
		constexpr f32_t fSelectionSlotPosX = 950.f;
		constexpr f32_t fSelectionSlotPosY[CEquip_Window::SELECTION_SLOT_COUNT] = { 280.f, 340.f, 400.f, 460.f };

		for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
		{
			EquipWindowDesc.fSelectionSlotX[i] = fSelectionSlotPosX;
			EquipWindowDesc.fSelectionSlotY[i] = fSelectionSlotPosY[i];
			EquipWindowDesc.fSelectionSlotSizeX[i] = 50.f;
			EquipWindowDesc.fSelectionSlotSizeY[i] = 60.f;
		}
	}

	fopen_s(&fp, "../Bin/Data/HUD_EquipWindow_Placements.dat", "rb");
	if (fp)
	{
		fread(&EquipWindowDesc, sizeof(CEquip_Window::EQUIP_WINDOW_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Equip_Window"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &EquipWindowDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CEquip_Window> pEquipWindowObj = dynamic_pointer_cast<CEquip_Window>(pObj);
	if (pMenuObj)
		pMenuObj->Set_EquipWindowFrame(pEquipWindowObj);

	CText::TEXT_DESC EquipTitleDesc{};
	EquipTitleDesc.fSizeX = 1.f;
	EquipTitleDesc.fSizeY = 1.f;
	EquipTitleDesc.fX = 640.f;
	EquipTitleDesc.fY = 185.f;
	EquipTitleDesc.fScale = 0.6f;

	fopen_s(&fp, "../Bin/Data/HUD_EquipTitle_Placements.dat", "rb");
	if (fp)
	{
		fread(&EquipTitleDesc, sizeof(CText::TEXT_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &EquipTitleDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CText> pEquipTitleText = dynamic_pointer_cast<CText>(pObj);
	if (pEquipTitleText)
		pEquipTitleText->Set_Text(TEXT("장비"));

	if (pEquipWindowObj)
		pEquipWindowObj->Set_TitleText(pEquipTitleText);

	CText::TEXT_DESC EquipTooltipDesc{};
	EquipTooltipDesc.fSizeX = 1.f;
	EquipTooltipDesc.fSizeY = 1.f;
	EquipTooltipDesc.fX = 640.f;
	EquipTooltipDesc.fY = 560.f;
	EquipTooltipDesc.fScale = 0.5f;

	fopen_s(&fp, "../Bin/Data/HUD_EquipTooltip_Placements.dat", "rb");
	if (fp)
	{
		fread(&EquipTooltipDesc, sizeof(CText::TEXT_DESC), 1, fp);
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &EquipTooltipDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CText> pEquipTooltipText = dynamic_pointer_cast<CText>(pObj);
	if (pEquipTooltipText)
		pEquipTooltipText->Set_Text(TEXT("장비할 아이템을 선택하십시오"));

	if (pEquipWindowObj)
		pEquipWindowObj->Set_TooltipText(pEquipTooltipText);

	if (m_pPlayer)
		m_pPlayer->Set_EquipWindowObject(pEquipWindowObj);

	/* Equip window slot 0/1: reflects the player's currently equipped weapon / shield, click to open selection */
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC EquipWeaponIconDesc{};
	EquipWeaponIconDesc.fSizeX = 50.f;
	EquipWeaponIconDesc.fSizeY = 50.f;
	EquipWeaponIconDesc.fX = 520.f;
	EquipWeaponIconDesc.fY = 320.f;
	EquipWeaponIconDesc.OnClick = [this]() { if (m_pPlayer) m_pPlayer->Open_WeaponSelection(); };

	fopen_s(&fp, "../Bin/Data/HUD_EquipWeaponIcon_Placements.dat", "rb");
	if (fp)
	{
		function<void()> OnClick = EquipWeaponIconDesc.OnClick;
		fread(&EquipWeaponIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		EquipWeaponIconDesc.OnClick = OnClick;
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &EquipWeaponIconDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CHUD_Slot_Icon> pEquipWeaponIcon = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
	if (pEquipWindowObj)
		pEquipWindowObj->Set_SlotItemIcon(0, pEquipWeaponIcon);

	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC EquipShieldIconDesc{};
	EquipShieldIconDesc.fSizeX = 50.f;
	EquipShieldIconDesc.fSizeY = 50.f;
	EquipShieldIconDesc.fX = 640.f;
	EquipShieldIconDesc.fY = 320.f;
	EquipShieldIconDesc.OnClick = [this]() { if (m_pPlayer) m_pPlayer->Open_ShieldSelection(); };

	fopen_s(&fp, "../Bin/Data/HUD_EquipShieldIcon_Placements.dat", "rb");
	if (fp)
	{
		function<void()> OnClick = EquipShieldIconDesc.OnClick;
		fread(&EquipShieldIconDesc, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 1, fp);
		EquipShieldIconDesc.OnClick = OnClick;
		fclose(fp);
	}

	pObj = nullptr;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &EquipShieldIconDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CHUD_Slot_Icon> pEquipShieldIcon = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
	if (pEquipWindowObj)
		pEquipWindowObj->Set_SlotItemIcon(1, pEquipShieldIcon);

	if (m_pPlayer)
		m_pPlayer->Set_EquipWindowIcons(pEquipWeaponIcon, pEquipShieldIcon);

	/* Elite Knight armor icons: one per equip window slot 2-5, in HD / BD / AM / LG order */
	{
		constexpr ITEM_ID eArmorItems[4] = { ITEM_ID::ELITE_KNIGHT_HEAD, ITEM_ID::ELITE_KNIGHT_BODY, ITEM_ID::ELITE_KNIGHT_ARM, ITEM_ID::ELITE_KNIGHT_LEG };
		constexpr f32_t fArmorSlotX[4] = { 760.f, 520.f, 640.f, 760.f };
		constexpr f32_t fArmorSlotY[4] = { 320.f, 410.f, 410.f, 410.f };

		CHUD_Slot_Icon::HUD_SLOT_ICON_DESC ArmorIconDescs[4]{};
		for (uint32_t i = 0; i < 4; ++i)
		{
			ArmorIconDescs[i].fSizeX = 50.f;
			ArmorIconDescs[i].fSizeY = 50.f;
			ArmorIconDescs[i].fX = fArmorSlotX[i];
			ArmorIconDescs[i].fY = fArmorSlotY[i];
		}

		fopen_s(&fp, "../Bin/Data/HUD_EquipArmorIcon_Placements.dat", "rb");
		if (fp)
		{
			fread(ArmorIconDescs, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), 4, fp);
			fclose(fp);
		}

		for (uint32_t i = 0; i < 4; ++i)
		{
			pObj = nullptr;
			if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
				ETOUI(LEVEL::GAMEPLAY), strLayerTag, &ArmorIconDescs[i], &pObj)))
				return E_FAIL;

			shared_ptr<CHUD_Slot_Icon> pArmorIcon = dynamic_pointer_cast<CHUD_Slot_Icon>(pObj);
			if (pArmorIcon)
				pArmorIcon->Set_Item(eArmorItems[i]);

			if (pEquipWindowObj)
				pEquipWindowObj->Set_SlotItemIcon(2 + i, pArmorIcon);
		}
	}

	/* Weapon/shield selection list: appears to the right of the window when slot 0/1 is clicked */
	{
		constexpr f32_t fSelectionIconX = 950.f;
		constexpr f32_t fSelectionTextX = 985.f;
		constexpr f32_t fSelectionY[CEquip_Window::SELECTION_SLOT_COUNT] = { 280.f, 340.f, 400.f, 460.f };

		CHUD_Slot_Icon::HUD_SLOT_ICON_DESC SelectionIconDescs[CEquip_Window::SELECTION_SLOT_COUNT]{};
		for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
		{
			SelectionIconDescs[i].fSizeX = 40.f;
			SelectionIconDescs[i].fSizeY = 40.f;
			SelectionIconDescs[i].fX = fSelectionIconX;
			SelectionIconDescs[i].fY = fSelectionY[i];
		}

		fopen_s(&fp, "../Bin/Data/HUD_EquipSelectionIcon_Placements.dat", "rb");
		if (fp)
		{
			fread(SelectionIconDescs, sizeof(CHUD_Slot_Icon::HUD_SLOT_ICON_DESC), CEquip_Window::SELECTION_SLOT_COUNT, fp);
			fclose(fp);
		}

		CText::TEXT_DESC SelectionTextDescs[CEquip_Window::SELECTION_SLOT_COUNT]{};
		for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
		{
			SelectionTextDescs[i].fX = fSelectionTextX;
			SelectionTextDescs[i].fY = fSelectionY[i];
			SelectionTextDescs[i].fScale = 0.5f;
		}

		fopen_s(&fp, "../Bin/Data/HUD_EquipSelectionText_Placements.dat", "rb");
		if (fp)
		{
			fread(SelectionTextDescs, sizeof(CText::TEXT_DESC), CEquip_Window::SELECTION_SLOT_COUNT, fp);
			fclose(fp);
		}

		for (uint32_t i = 0; i < CEquip_Window::SELECTION_SLOT_COUNT; ++i)
		{
			pObj = nullptr;
			if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_HUD_Slot_Icon"),
				ETOUI(LEVEL::GAMEPLAY), strLayerTag, &SelectionIconDescs[i], &pObj)))
				return E_FAIL;

			if (pEquipWindowObj)
				pEquipWindowObj->Set_SelectionSlotIcon(i, dynamic_pointer_cast<CHUD_Slot_Icon>(pObj));

			pObj = nullptr;
			if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
				ETOUI(LEVEL::GAMEPLAY), strLayerTag, &SelectionTextDescs[i], &pObj)))
				return E_FAIL;

			if (pEquipWindowObj)
				pEquipWindowObj->Set_SelectionSlotText(i, dynamic_pointer_cast<CText>(pObj));
		}
	}

	return S_OK;
}

unique_ptr<CLevel_GamePlay> CLevel_GamePlay::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CLevel_GamePlay>(new CLevel_GamePlay(pDevice, pContext));

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_GamePlay");
		return nullptr;
	}

	return pInstance;
}
