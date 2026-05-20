#include "Level_Tool.h"

#include "GameInstance.h"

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
	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround"))))
		return E_FAIL;
	if (FAILED(Ready_Layer_Object(TEXT("Layer_Object"))))
		return E_FAIL;
	if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
		return E_FAIL;
	if (FAILED(Ready_Layer_Boss(TEXT("Layer_Boss"))))
		return E_FAIL;
	if (FAILED(Ready_Layer_UI(TEXT("Layer_UI"))))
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
	SetWindowText(g_hWnd, TEXT("툴레벨입니다."));
#endif

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	ImGui::ShowDemoWindow();

	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_Camera(const wstring_t& strLayerTag)
{
	return S_OK;
}

HRESULT CLevel_Tool::Ready_Layer_BackGround(const wstring_t& strLayerTag)
{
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

void CLevel_Tool::Free()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}