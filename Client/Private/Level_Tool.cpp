#include "Level_Tool.h"

#include "GameInstance.h"

#include "Camera_Free.h"
#include "Map.h"

#undef new
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#define new DBG_NEW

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

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Map(TEXT("Layer_Map"))))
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

HRESULT CLevel_Tool::Ready_Layer_Camera(const wstring_t& strLayerTag)
{
	CCamera_Free::CAMERA_FREE_DESC CameraDesc{};
	CameraDesc.vEye = float3_t(0.f, 3.f, -5.f);
	CameraDesc.vAt = float3_t(0.f, 1.f, 0.f);
	CameraDesc.fFovY = 60.f;
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 1000.f;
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
	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_UI(const wstring_t& strLayerTag)
{
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::TOOL), TEXT("Prototype_GameObject_Button"),
		ETOUI(LEVEL::TOOL), strLayerTag)))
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

	ImGui::Text("== Hollow ==");

	ImGui::DragFloat3("Position##new", &m_InputDesc.vPosition.x, 0.1f);
	ImGui::SliderFloat("Rotation##new", &m_InputDesc.fRotation, 0.f, 359.f);
	ImGui::DragFloat3("Scale##new",    &m_InputDesc.vScale.x,    0.01f, 0.01f, 100.f);

	const char* variantNames[] = { "KNIFE", "CLUB", "BOW" };
	int32_t iVariant = static_cast<int32_t>(m_InputDesc.eVariant);
	if (ImGui::Combo("Variant##new", &iVariant, variantNames, 3))
		m_InputDesc.eVariant = static_cast<CHollow::VARIANT>(iVariant);

	if (ImGui::Button("Add"))
	{
		shared_ptr<CGameObject> pObj;
		CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Hollow"),
			ETOUI(LEVEL::TOOL), TEXT("Layer_Monster"), &m_InputDesc, &pObj);

		if (pObj)
		{
			m_PlacedHollows.push_back(m_InputDesc);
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
	}

	ImGui::Separator();
	if (ImGui::Button("Save"))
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

void CLevel_Tool::Free()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}