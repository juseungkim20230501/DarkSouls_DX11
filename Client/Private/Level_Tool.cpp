#include "Level_Tool.h"

#include "GameInstance.h"

#include "Camera_Free.h"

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

	//auto allTags = CGameInstance::Get().Get_PrototypeTags(ETOUI(LEVEL::TOOL));

	//for (const auto& tag : allTags)
	//{
	//	if (tag.find(L"Prototype_GameObject_") != wstring_t::npos)
	//		m_SpawnableTags.push_back(tag);
	//}

	//if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
	//	return E_FAIL;
	//if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround"))))
	//	return E_FAIL;
	//if (FAILED(Ready_Layer_Object(TEXT("Layer_Object"))))
	//	return E_FAIL;
	//if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
	//	return E_FAIL;
	//if (FAILED(Ready_Layer_Boss(TEXT("Layer_Boss"))))
	//	return E_FAIL;
	//if (FAILED(Ready_Layer_UI(TEXT("Layer_UI"))))
	//	return E_FAIL;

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
	SetWindowText(g_hWnd, TEXT("�������Դϴ�."));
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
	CCamera_Free::CAMERA_FREE_DESC		CameraDesc{};
	CameraDesc.vEye = float3_t(-20.f, 20.f, -20.f);
	CameraDesc.vAt = float3_t(0.f, 0.f, 0.f);
	CameraDesc.fFovY = 60.f;
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 1000.f;
	CameraDesc.fSpeedPerSec = 20.f;
	CameraDesc.fRotationPerSec = 180.f;
	CameraDesc.fMouseSensor = 1.f;

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::TOOL), TEXT("Prototype_GameObject_Camera_Free"),
		ETOUI(LEVEL::TOOL), strLayerTag, &CameraDesc)))
		return E_FAIL;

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

	for (int32_t i = 0; i < static_cast<int32_t>(m_SpawnableTags.size()); ++i)
	{
		string narrowTag(m_SpawnableTags[i].begin(), m_SpawnableTags[i].end());
		if (ImGui::Selectable(narrowTag.c_str(), m_iSelectedTag == i))
			m_iSelectedTag = i;
	}

	if (ImGui::Button("Spawn") && !m_SpawnableTags.empty())
	{
		CGameInstance::Get().Add_GameObject_to_Layer(
			ETOUI(LEVEL::TOOL),
			m_SpawnableTags[m_iSelectedTag],
			ETOUI(LEVEL::TOOL),
			TEXT("Layer_Object")
		);
	}

	ImGui::End();
}

void CLevel_Tool::Free()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}