#include "Level_Tool.h"

#include "GameInstance.h"

#include "Camera_Free.h"
#include "Map.h"
#include "Breakable_Wall.h"
#include "Button.h"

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

void CLevel_Tool::Free()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}