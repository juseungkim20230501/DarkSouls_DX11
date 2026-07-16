#include "Level_GamePlay.h"

#include "Map.h"
#include "Breakable_Floor.h"
#include "Breakable_Wall.h"
#include "Breakable_Balcony.h"
#include "Bonfire.h"
#include "Wrecking_Ball.h"
#include "Ladder.h"
#include "Cell_Gate.h"
#include "Big_Gate.h"
#include "Shutter_Gate.h"
#include "Stone_Gate.h"
#include "Elite_Knight.h"

#include "Camera_Player.h"
#include "Camera_Free.h"

#include "Hollow.h"

#include "Asylum_Demon.h"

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

	if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Boss(TEXT("Layer_Boss"))))
		return E_FAIL;

	CGameInstance::Get().Set_CursorLock(true);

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
	LightDesc.vDirection = float4_t(1.f, -1.f, -1.f, 0.f);
	LightDesc.vDiffuse = float4_t(1.f, 1.f, 1.f, 1.f);
	LightDesc.vAmbient = float4_t(0.4f, 0.4f, 0.4f, 1.f);
	LightDesc.vSpecular = float4_t(1.f, 1.f, 1.f, 1.f);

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


	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Camera_Player"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &CameraDesc)))
		return E_FAIL;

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

		shared_ptr<CGameObject> pObj;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Breakable_Wall"),
			ETOUI(LEVEL::GAMEPLAY), strLayerTag, &desc, &pObj)))
		{
			fclose(fp2);
			return E_FAIL;
		}

		if (m_pCollision)
			dynamic_pointer_cast<CBreakable_Wall>(pObj)->Set_CollisionTarget(m_pCollision);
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
