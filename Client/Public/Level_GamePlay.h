#pragma once

#include "Client_Defines.h"
#include "Level.h"
#include "Player.h"

NS_BEGIN(Engine)
class CCollision;
NS_END

NS_BEGIN(Client)

class CAsylum_Demon;
class CCamera_Player;
class CHUD_Title;

class CLevel_GamePlay final : public CLevel
{
private:
	CLevel_GamePlay(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CLevel_GamePlay();

public:
	virtual HRESULT Initialize() override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	shared_ptr<CPlayer>           m_pPlayer    = { nullptr };
	shared_ptr<CCollision> m_pCollision = { nullptr };
	shared_ptr<CAsylum_Demon> m_pBoss = { nullptr };
	shared_ptr<CCamera_Player> m_pCamera = { nullptr };
	shared_ptr<CHUD_Title> m_pTitle = { nullptr };

private:
	HRESULT Ready_Lights();
	HRESULT Ready_Layer_Camera(const wstring_t& strLayerTag, const float4x4_t* pPlayerWorldMatrix);
	HRESULT Ready_Layer_BackGround(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Player(const wstring_t& strLayerTag, const float4x4_t** ppOutPlayerWorldMatrix);
	HRESULT Ready_Layer_Monster(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Boss(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Object(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_UI(const wstring_t& strLayerTag);

public:
	static unique_ptr<CLevel_GamePlay> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
};

NS_END