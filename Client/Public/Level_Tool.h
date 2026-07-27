#pragma once

#include "Client_Defines.h"
#include "Level.h"

#include "Hollow.h"
#include "Asylum_Demon.h"
#include "Breakable_Floor.h"
#include "Breakable_Wall.h"
#include "Breakable_Balcony.h"
#include "Bonfire.h"
#include "Torch.h"
#include "Wrecking_Ball.h"
#include "Ladder.h"
#include "Cell_Gate.h"
#include "Big_Gate.h"
#include "Shutter_Gate.h"
#include "Stone_Gate.h"
#include "Elite_Knight.h"
#include "Item.h"
#include "HUD_Equip.h"
#include "HUD_Gauge.h"
#include "HUD_Boss_Gauge.h"
#include "HUD_Monster_Gauge.h"
#include "HUD_LockOn_Reticle.h"
#include "HUD_Icon.h"
#include "HUD_Interact.h"
#include "HUD_Gain.h"
#include "HUD_Title.h"
#include "HUD_Slot_Icon.h"
#include "Menu.h"
#include "Equip_Window.h"
#include "Text.h"

NS_BEGIN(Engine)
class CTexture;
NS_END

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

	/* For. Object_Breakable_Balcony */
	vector<CBreakable_Balcony::BREAKABLEBALCONY_DESC> m_PlacedBreakableBalcony;
	vector<shared_ptr<CBreakable_Balcony>>            m_PlacedBreakableBalconyObjects;
	int32_t                                           m_iSelectedBreakableBalcony = { -1 };
	CBreakable_Balcony::BREAKABLEBALCONY_DESC         m_InputBreakableBalconyDesc = {};

	/* For. Object_Bonfire */
	vector<CBonfire::BONFIRE_DESC>				m_PlacedBonfire;
	vector<shared_ptr<CBonfire>>				m_PlacedBonfireObjects;
	int32_t                                     m_iSelectedBonfire = { -1 };
	CBonfire::BONFIRE_DESC						m_InputBonfireDesc = {};

	/* For. Object_Torch */
	vector<CTorch::TORCH_DESC>					m_PlacedTorch;
	vector<shared_ptr<CTorch>>					m_PlacedTorchObjects;
	int32_t                                     m_iSelectedTorch = { -1 };
	CTorch::TORCH_DESC							m_InputTorchDesc = {};

	/* For. Object_Wrecking_Ball */
	vector<CWrecking_Ball::WRECKINGBALL_DESC>	m_PlacedWreckingBall;
	vector<shared_ptr<CWrecking_Ball>>			m_PlacedWreckingBallObjects;
	int32_t                                     m_iSelectedWreckingBall = { -1 };
	CWrecking_Ball::WRECKINGBALL_DESC			m_InputWreckingBallDesc = {};

	/* For. Object_Ladder */
	vector<CLadder::LADDER_DESC>				m_PlacedLadder;
	vector<shared_ptr<CLadder>>					m_PlacedLadderObjects;
	int32_t                                     m_iSelectedLadder = { -1 };
	CLadder::LADDER_DESC						m_InputLadderDesc = {};

	/* For. Object_Cell_Gate */
	vector<CCell_Gate::CELLGATE_DESC>			m_PlacedCellGate;
	vector<shared_ptr<CCell_Gate>>				m_PlacedCellGateObjects;
	int32_t                                     m_iSelectedCellGate = { -1 };
	CCell_Gate::CELLGATE_DESC					m_InputCellGateDesc = {};

	/* For. Object_Big_Gate */
	vector<CBig_Gate::BIGGATE_DESC>			m_PlacedBigGate;
	vector<shared_ptr<CBig_Gate>>				m_PlacedBigGateObjects;
	int32_t                                     m_iSelectedBigGate = { -1 };
	CBig_Gate::BIGGATE_DESC					m_InputBigGateDesc = {};

	/* For. Object_Shutter_Gate */
	vector<CShutter_Gate::SHUTTERGATE_DESC>	m_PlacedShutterGate;
	vector<shared_ptr<CShutter_Gate>>			m_PlacedShutterGateObjects;
	int32_t                                     m_iSelectedShutterGate = { -1 };
	CShutter_Gate::SHUTTERGATE_DESC			m_InputShutterGateDesc = {};

	/* For. Object_Stone_Gate */
	vector<CStone_Gate::STONEGATE_DESC>		m_PlacedStoneGate;
	vector<shared_ptr<CStone_Gate>>				m_PlacedStoneGateObjects;
	int32_t                                     m_iSelectedStoneGate = { -1 };
	CStone_Gate::STONEGATE_DESC				m_InputStoneGateDesc = {};

	/* For. NPC_Elite_Knight */
	vector<CElite_Knight::ELITEKNIGHT_DESC>	m_PlacedEliteKnight;
	vector<shared_ptr<CElite_Knight>>			m_PlacedEliteKnightObjects;
	int32_t                                     m_iSelectedEliteKnight = { -1 };
	CElite_Knight::ELITEKNIGHT_DESC			m_InputEliteKnightDesc = {};

	/* For. Object_Item */
	vector<CItem::ITEM_DESC>					m_PlacedItem;
	vector<shared_ptr<CItem>>					m_PlacedItemObjects;
	int32_t                                     m_iSelectedItem = { -1 };
	CItem::ITEM_DESC							m_InputItemDesc = {};

	/* For. HUD_Equip */
	shared_ptr<CHUD_Equip>						m_pHUDEquipObject;
	CHUD_Equip::HUD_EQUIP_DESC					m_InputHUDDesc = {};

	/* For. HUD_Gauge (HP / Stamina) */
	shared_ptr<CHUD_Gauge>						m_pHPGaugeObject;
	CHUD_Gauge::HUD_GAUGE_DESC					m_InputHPGaugeDesc = {};
	shared_ptr<CHUD_Gauge>						m_pStaminaGaugeObject;
	CHUD_Gauge::HUD_GAUGE_DESC					m_InputStaminaGaugeDesc = {};

	/* For. HUD_Boss_Gauge */
	shared_ptr<CHUD_Boss_Gauge>					m_pBossGaugeObject;
	CHUD_Boss_Gauge::HUD_BOSS_GAUGE_DESC			m_InputBossGaugeDesc = {};

	/* For. HUD_Monster_Gauge */
	shared_ptr<CHUD_Monster_Gauge>					m_pMonsterGaugeObject;
	CHUD_Monster_Gauge::HUD_MONSTER_GAUGE_DESC		m_InputMonsterGaugeDesc = {};

	/* For. HUD_LockOn_Reticle */
	shared_ptr<CHUD_LockOn_Reticle>					m_pLockOnReticleObject;
	CHUD_LockOn_Reticle::HUD_LOCKON_RETICLE_DESC		m_InputLockOnReticleDesc = {};

	/* For. HUD_Icon */
	shared_ptr<CHUD_Icon>						m_pHUDIconObject;
	CHUD_Icon::HUD_ICON_DESC					m_InputHUDIconDesc = {};

	/* For. HUD_Interact */
	shared_ptr<CHUD_Interact>					m_pHUDInteractObject;
	CHUD_Interact::HUD_INTERACT_DESC			m_InputHUDInteractDesc = {};

	/* For. HUD_Gain */
	shared_ptr<CHUD_Gain>						m_pHUDGainObject;
	CHUD_Gain::HUD_GAIN_DESC					m_InputHUDGainDesc = {};

	/* For. HUD_Title */
	shared_ptr<CHUD_Title>						m_pHUDTitleObject;
	CHUD_Title::HUD_TITLE_DESC					m_InputHUDTitleDesc = {};

	/* For. HUD_Slot_Icon (Weapon / Shield / Potion) */
	shared_ptr<CHUD_Slot_Icon>					m_pWeaponSlotIconObject;
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC			m_InputWeaponSlotIconDesc = {};
	shared_ptr<CHUD_Slot_Icon>					m_pShieldSlotIconObject;
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC			m_InputShieldSlotIconDesc = {};
	shared_ptr<CHUD_Slot_Icon>					m_pPotionSlotIconObject;
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC			m_InputPotionSlotIconDesc = {};

	/* For. Menu (menu window panel) */
	shared_ptr<CMenu>							m_pMenuObject;
	CMenu::MENU_DESC							m_InputMenuDesc = {};
	shared_ptr<CText>							m_pMenuTooltipTextObject;
	CText::TEXT_DESC							m_InputMenuTooltipDesc = {};
	shared_ptr<CEquip_Window>					m_pEquipWindowObject;
	CEquip_Window::EQUIP_WINDOW_DESC			m_InputEquipWindowDesc = {};
	shared_ptr<CText>							m_pEquipTitleTextObject;
	CText::TEXT_DESC							m_InputEquipTitleDesc = {};
	shared_ptr<CText>							m_pEquipTooltipTextObject;
	CText::TEXT_DESC							m_InputEquipTooltipDesc = {};
	shared_ptr<CHUD_Slot_Icon>					m_pArmorIconObjects[4];
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC			m_InputArmorIconDesc[4] = {};
	shared_ptr<CHUD_Slot_Icon>					m_pEquipWeaponIconObject;
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC			m_InputEquipWeaponIconDesc = {};
	shared_ptr<CHUD_Slot_Icon>					m_pEquipShieldIconObject;
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC			m_InputEquipShieldIconDesc = {};
	shared_ptr<CHUD_Slot_Icon>					m_pEquipSelectionIconObjects[CEquip_Window::SELECTION_SLOT_COUNT];
	CHUD_Slot_Icon::HUD_SLOT_ICON_DESC			m_InputEquipSelectionIconDesc[CEquip_Window::SELECTION_SLOT_COUNT] = {};
	shared_ptr<CText>							m_pEquipSelectionTextObjects[CEquip_Window::SELECTION_SLOT_COUNT];
	CText::TEXT_DESC							m_InputEquipSelectionTextDesc[CEquip_Window::SELECTION_SLOT_COUNT] = {};

	/* For. Atlas UV Picker */
	unique_ptr<CTexture>						m_pAtlasPreviewTexture;
	uint32_t									m_iAtlasTexWidth = {}, m_iAtlasTexHeight = {};
	int32_t										m_iSelectedAtlas = {};
	bool_t										m_isAtlasDragging = { false };
	float2_t									m_vAtlasDragStart = {};
	float2_t									m_vPickedUVMin = {};
	float2_t									m_vPickedUVMax = {};

private:
	void Render_Panel_Spawn();
	void Render_Panel_Atlas_Picker();
	HRESULT Load_Atlas_Preview(const tchar_t* pFilePath);
	void Apply_Transform(shared_ptr<CHollow> pHollow, const CHollow::HOLLOW_DESC& desc);
	void Apply_Transform(shared_ptr<CAsylum_Demon> pAsylumDemon, const CAsylum_Demon::ASYLUMDEMON_DESC& desc);
	void Apply_Transform(shared_ptr<CBreakable_Floor> pBreakableFloor, const CBreakable_Floor::BREAKABLEFLOOR_DESC& desc);
	void Apply_Transform(shared_ptr<CBreakable_Wall> pBreakableWall, const CBreakable_Wall::BREAKABLEWALL_DESC& desc);
	void Apply_Transform(shared_ptr<CBreakable_Balcony> pBreakableBalcony, const CBreakable_Balcony::BREAKABLEBALCONY_DESC& desc);
	void Apply_Transform(shared_ptr<CBonfire> pBonfire, const CBonfire::BONFIRE_DESC& desc);
	void Apply_Transform(shared_ptr<CTorch> pTorch, const CTorch::TORCH_DESC& desc);
	void Apply_Transform(shared_ptr<CWrecking_Ball> pWreckingBall, const CWrecking_Ball::WRECKINGBALL_DESC& desc);
	void Apply_Transform(shared_ptr<CLadder> pLadder, const CLadder::LADDER_DESC& desc);
	void Apply_Transform(shared_ptr<CCell_Gate> pCellGate, const CCell_Gate::CELLGATE_DESC& desc);
	void Apply_Transform(shared_ptr<CBig_Gate> pBigGate, const CBig_Gate::BIGGATE_DESC& desc);
	void Apply_Transform(shared_ptr<CShutter_Gate> pShutterGate, const CShutter_Gate::SHUTTERGATE_DESC& desc);
	void Apply_Transform(shared_ptr<CStone_Gate> pStoneGate, const CStone_Gate::STONEGATE_DESC& desc);
	void Apply_Transform(shared_ptr<CElite_Knight> pEliteKnight, const CElite_Knight::ELITEKNIGHT_DESC& desc);
	void Apply_Transform(shared_ptr<CItem> pItem, const CItem::ITEM_DESC& desc);

private:
	HRESULT Ready_Lights();
	HRESULT Ready_Layer_Camera(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Map(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_BackGround(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Object(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Monster(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_Boss(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_UI(const wstring_t& strLayerTag);
	HRESULT Ready_Layer_HUD(const wstring_t& strLayerTag);

public:
	static unique_ptr<CLevel_Tool> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	void Free();
};

NS_END