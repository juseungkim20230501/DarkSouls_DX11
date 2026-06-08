#include "Level_GamePlay.h"

#include "Map.h"
#include "Camera_Free.h"

#include "GameInstance.h"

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

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_Map"))))
		return E_FAIL;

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

HRESULT CLevel_GamePlay::Ready_Layer_Camera(const wstring_t& strLayerTag)
{
	CCamera_Free::CAMERA_FREE_DESC CameraDesc{};
	CameraDesc.vEye = float3_t(-13.74f, -8.f, -2.f);
	CameraDesc.vAt = float3_t(-13.74f, -12.14f, -27.64f);
	CameraDesc.fFovY = 60.f;
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 1000.f;
	CameraDesc.fSpeedPerSec = 20.f;
	CameraDesc.fRotationPerSec = 90.f;
	CameraDesc.fMouseSensor = 0.1f;

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Camera_Free"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &CameraDesc)))
		return E_FAIL;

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
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m9000B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m9100B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

	MapDesc.strModelPrototypeTag = TEXT("Prototype_Component_Model_m9999B1A18");
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Map"),
		ETOUI(LEVEL::GAMEPLAY), strLayerTag, &MapDesc)))
		return E_FAIL;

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
