#pragma once

#include "Client_Defines.h"
#include "Level.h"

#include "Hollow.h"
#include "Asylum_Demon.h"
#include "Breakable_Floor.h"
#include "Breakable_Wall.h"

NS_BEGIN(Client)

class CLevel_Tool final : public CLevel
{
private:
	CLevel_Tool(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CLevel_Tool();

public:
	virtual HRESULT Initialize() override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	vector<wstring_t>              m_SpawnableTags;
	int32_t                        m_iSelectedTag    = {};

	/* For. Monster_Hollow */
	vector<CHollow::HOLLOW_DESC>    m_PlacedHollows;
	vector<shared_ptr<CHollow>>     m_PlacedHollowObjects;
	int32_t                         m_iSelectedHollow = { -1 };
	CHollow::HOLLOW_DESC            m_InputHollowDesc = {};

	/* For. Boss_AsylumDemon */
	vector<CAsylum_Demon::ASYLUMDEMON_DESC>    m_PlacedAsylumDemons;
	vector<shared_ptr<CAsylum_Demon>>     m_PlacedAsylumDemonObjects;
	int32_t                         m_iSelectedAsylumDemon = { -1 };
	CAsylum_Demon::ASYLUMDEMON_DESC            m_InputAsylumDemonDesc = {};

	/* For. Object_Breakable_Floor */
	vector<CBreakable_Floor::BREAKABLEFLOOR_DESC> m_PlacedBreakableFloor;
	vector<shared_ptr<CBreakable_Floor>> m_PlacedBreakableFloorObjects;
	int32_t								m_iSelectedBreakableFloor = { -1 };
	CBreakable_Floor::BREAKABLEFLOOR_DESC	m_InputBreakableFloorDesc = {};

	/* For. Object_Breakable_Wall */
	vector<CBreakable_Wall::BREAKABLEWALL_DESC> m_PlacedBreakableWall;
	vector<shared_ptr<CBreakable_Wall>>         m_PlacedBreakableWallObjects;
	int32_t                                     m_iSelectedBreakableWall = { -1 };
	CBreakable_Wall::BREAKABLEWALL_DESC         m_InputBreakableWallDesc = {};

private:
	void Render_Panel_Spawn();
	void Apply_Transform(shared_ptr<CHollow> pHollow, const CHollow::HOLLOW_DESC& desc);
	void Apply_Transform(shared_ptr<CAsylum_Demon> pAsylumDemon, const CAsylum_Demon::ASYLUMDEMON_DESC& desc);
	void Apply_Transform(shared_ptr<CBreakable_Floor> pBreakableFloor, const CBreakable_Floor::BREAKABLEFLOOR_DESC& desc);
	void Apply_Transform(shared_ptr<CBreakable_Wall> pBreakableWall, const CBreakable_Wall::BREAKABLEWALL_DESC& desc);

private:
	HRESULT Ready_Layer_Camera(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Map(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_BackGround(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Object(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Monster(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Boss(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_UI(const wstring_t& strLayerTag);

public:
	static unique_ptr<CLevel_Tool> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	void Free();
};

NS_END