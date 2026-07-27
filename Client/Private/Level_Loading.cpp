#include "Level_Loading.h"
#include "Loader.h"

#include "Level_Tool.h"
#include "Level_Logo.h"
#include "Level_GamePlay.h"
#include "GameInstance.h"

#include "Sequence_Loading.h"

CLevel_Loading::CLevel_Loading(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CLevel { pDevice, pContext }
{
}

CLevel_Loading::~CLevel_Loading()
{
}

HRESULT CLevel_Loading::Initialize(LEVEL eNextLevelID)
{
	if (FAILED(__super::Initialize()))
		return E_FAIL;

	m_eNextLevelID = eNextLevelID;

	if (FAILED(Ready_For_Level_Loading()))
		return E_FAIL;

	if (FAILED(Ready_Layer_UI(TEXT("Layer_UI"))))
		return E_FAIL;

	m_pLoader = CLoader::Create(m_pDevice, m_pContext, m_eNextLevelID);

	if (!m_pLoader)
		return E_FAIL;

	return S_OK;
}

void CLevel_Loading::Update(f32_t fTimeDelta)
{
	//m_fTimeAcc += fTimeDelta;

	if (!m_pLoader)
		return;

	if (/*m_fTimeAcc >= 5.f*/ CGameInstance::Get().Get_DIKeyState(DIK_RETURN) & 0x80 && m_pLoader->Finished())
	{
		unique_ptr<CLevel> pNewLevel = { nullptr };

		switch (m_eNextLevelID)
		{
		case Client::LEVEL::LOGO:
			pNewLevel = CLevel_Logo::Create(m_pDevice, m_pContext);
			break;

		case Client::LEVEL::GAMEPLAY:
			pNewLevel = CLevel_GamePlay::Create(m_pDevice, m_pContext);
			break;

		case Client::LEVEL::TOOL:
			pNewLevel = CLevel_Tool::Create(m_pDevice, m_pContext);
			break;
		}

		if (FAILED(CGameInstance::Get().Change_Level(ETOUI(m_eNextLevelID), move(pNewLevel))))
		{
			MSG_BOX("Failed to Change Level");
			return;
		}

		return;
	}

	__super::Update(fTimeDelta);
}

HRESULT CLevel_Loading::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

#ifdef _DEBUG
	if (m_pLoader)
		m_pLoader->Print_Text();
#endif // _DEBUG


	return S_OK;
}

HRESULT CLevel_Loading::Ready_For_Level_Loading()
{
	/* For. Prototype_Component_Texture_Sequence_Loading */
	if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOADING), TEXT("Prototype_Component_Texture_Sequence_Loading"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Loading/soul_sequence.dds"), 1))))
		return E_FAIL;

	/* For. Prototype_GameObject_Sequence_Loading */
	if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOADING), TEXT("Prototype_GameObject_Sequence_Loading"),
		CSequence_Loading::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Loading::Ready_Layer_UI(const wstring_t& strLayerTag)
{
	CSequence_Loading::SEQUENCE_LOADING_DESC SequenceLoadingDesc{};
	SequenceLoadingDesc.iNumRows = 4;
	SequenceLoadingDesc.iNumCols = 8;

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::LOADING), TEXT("Prototype_GameObject_Sequence_Loading"),
		ETOUI(LEVEL::LOADING), strLayerTag, &SequenceLoadingDesc)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CLevel_Loading> CLevel_Loading::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, LEVEL eNextLevelID)
{
	auto pInstance = unique_ptr<CLevel_Loading>(new CLevel_Loading(pDevice, pContext));

	if (FAILED(pInstance->Initialize(eNextLevelID)))
	{
		MSG_BOX("Failed to Created : CLevel_Loading");
		return nullptr;
	}

	return pInstance;
}
