#pragma once

#include "Client_Defines.h"
#include "Level.h"

NS_BEGIN(Client)

class CLevel_Loading final : public CLevel
{
private:
	CLevel_Loading(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CLevel_Loading();

public:
	virtual HRESULT Initialize(LEVEL eNextLevelID);
	virtual void Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	LEVEL m_eNextLevelID = { LEVEL::END };
	unique_ptr<class CLoader> m_pLoader = { nullptr };

	f32_t m_fTimeAcc = {};

private:
	HRESULT Ready_For_Level_Loading();
	HRESULT Ready_Layer_UI(const wstring_t& strLayerTag);

public:
	static unique_ptr<CLevel_Loading> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, LEVEL eNextLevelID);
};

NS_END