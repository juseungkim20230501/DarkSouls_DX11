#include "Level_Logo.h"

#include "Level_Loading.h"
#include "Button.h"
#include "Text.h"
#include "GameInstance.h"

CLevel_Logo::CLevel_Logo(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CLevel { pDevice, pContext }
{
}

CLevel_Logo::~CLevel_Logo()
{
}

HRESULT CLevel_Logo::Initialize()
{
	if (FAILED(__super::Initialize()))
		return E_FAIL;

	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_UI(TEXT("Layer_UI"))))
		return E_FAIL;

	CGameInstance::Get().Play_BGM(TEXT("BGM_Title"), 0.5f);

	return S_OK;
}

void CLevel_Logo::Update(f32_t fTimeDelta)
{
	if (m_isRequestChange || CGameInstance::Get().Get_DIKeyState(DIK_SPACE) & 0x80)
	{
		CGameInstance::Get().Stop_BGM();

		if (FAILED(CGameInstance::Get().Change_Level(ETOUI(LEVEL::LOADING), CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL::GAMEPLAY))))
		{
			MSG_BOX("Failed to Change Level");
			return;
		}

		return;
	}

	__super::Update(fTimeDelta);
}

HRESULT CLevel_Logo::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

#ifdef _DEBUG
	SetWindowText(g_hWnd, TEXT("Level Logo"));
#endif

	return S_OK;
}

HRESULT CLevel_Logo::Ready_Layer_BackGround(const wstring_t& strLayerTag)
{
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::LOGO), TEXT("Prototype_GameObject_BackGround"),
		ETOUI(LEVEL::LOGO), strLayerTag)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Logo::Ready_Layer_UI(const wstring_t& strLayerTag)
{
	CButton::BUTTON_DESC Desc{};

	Desc.fSizeX = 300.f;
	Desc.fSizeY = 50.f;
	Desc.fX = 640.f;
	Desc.fY = 550.f;
	Desc.OnClick = [this]()
	{
		m_isRequestChange = true;
	};

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::LOGO), TEXT("Prototype_GameObject_Button"),
		ETOUI(LEVEL::LOGO), strLayerTag, &Desc)))
		return E_FAIL;

	CText::TEXT_DESC TextDesc{};
	TextDesc.fSizeX = 1.f;
	TextDesc.fSizeY = 1.f;
	TextDesc.fX = 555.f;
	TextDesc.fY = 550.f;
	TextDesc.fScale = 0.6f;
	TextDesc.bFadeIn = true;

	shared_ptr<CGameObject> pObj{};
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"),
		ETOUI(LEVEL::LOGO), strLayerTag, &TextDesc, &pObj)))
		return E_FAIL;

	shared_ptr<CText> pText = dynamic_pointer_cast<CText>(pObj);
	if (pText)
		pText->Set_Text(TEXT("PRESS START"));

	return S_OK;
}

unique_ptr<CLevel_Logo> CLevel_Logo::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CLevel_Logo>(new CLevel_Logo(pDevice, pContext));

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_Logo");
		return nullptr;
	}

	return pInstance;
}
