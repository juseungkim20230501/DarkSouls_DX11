#pragma once

#include "Client_Defines.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CText;
class CHUD_Slot_Icon;

class CEquip_Window final : public CUIObject
{
public:
	static constexpr uint32_t SLOT_ICON_COUNT = 6;
	static constexpr uint32_t SELECTION_SLOT_COUNT = 4;

	typedef struct tagEquipWindowDesc : public CUIObject::UIOBJECT_DESC
	{
		f32_t fIconX, fIconY, fIconSizeX, fIconSizeY;
		f32_t fWeaponTypeIconX, fWeaponTypeIconY, fWeaponTypeIconSizeX, fWeaponTypeIconSizeY;
		f32_t fShieldTypeIconX, fShieldTypeIconY, fShieldTypeIconSizeX, fShieldTypeIconSizeY;
		f32_t fArmorTypeIconX, fArmorTypeIconY, fArmorTypeIconSizeX, fArmorTypeIconSizeY;
		f32_t fSlotIconX[SLOT_ICON_COUNT]{}, fSlotIconY[SLOT_ICON_COUNT]{};
		f32_t fSlotIconSizeX[SLOT_ICON_COUNT]{}, fSlotIconSizeY[SLOT_ICON_COUNT]{};
		f32_t fSelectionSlotX[SELECTION_SLOT_COUNT]{}, fSelectionSlotY[SELECTION_SLOT_COUNT]{};
		f32_t fSelectionSlotSizeX[SELECTION_SLOT_COUNT]{}, fSelectionSlotSizeY[SELECTION_SLOT_COUNT]{};
	} EQUIP_WINDOW_DESC;

private:
	CEquip_Window(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CEquip_Window();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_Visible(bool_t bVisible);
	void Set_IconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_WeaponTypeIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_ShieldTypeIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_ArmorTypeIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_SlotIconRect(uint32_t iIndex, f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_SelectionSlotRect(uint32_t iIndex, f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_TitleText(shared_ptr<CText> pTitleText);
	void Set_TooltipText(shared_ptr<CText> pTooltipText);
	void Set_SlotItemIcon(uint32_t iIndex, shared_ptr<CHUD_Slot_Icon> pIcon);

	void Set_SelectionSlotIcon(uint32_t iIndex, shared_ptr<CHUD_Slot_Icon> pIcon);
	void Set_SelectionSlotText(uint32_t iIndex, shared_ptr<CText> pText);
	void Show_Selection(const vector<ITEM_ID>& items, function<void(ITEM_ID)> OnSelect);
	void Hide_Selection();

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Frame = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Icon = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_TypeIcon = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_SlotIcon = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };

private:
	f32_t m_fIconX{}, m_fIconY{}, m_fIconSizeX{}, m_fIconSizeY{};
	f32_t m_fWeaponTypeIconX{}, m_fWeaponTypeIconY{}, m_fWeaponTypeIconSizeX{}, m_fWeaponTypeIconSizeY{};
	f32_t m_fShieldTypeIconX{}, m_fShieldTypeIconY{}, m_fShieldTypeIconSizeX{}, m_fShieldTypeIconSizeY{};
	f32_t m_fArmorTypeIconX{}, m_fArmorTypeIconY{}, m_fArmorTypeIconSizeX{}, m_fArmorTypeIconSizeY{};
	f32_t m_fSlotIconX[SLOT_ICON_COUNT]{}, m_fSlotIconY[SLOT_ICON_COUNT]{};
	f32_t m_fSlotIconSizeX[SLOT_ICON_COUNT]{}, m_fSlotIconSizeY[SLOT_ICON_COUNT]{};
	f32_t m_fSelectionSlotX[SELECTION_SLOT_COUNT]{}, m_fSelectionSlotY[SELECTION_SLOT_COUNT]{};
	f32_t m_fSelectionSlotSizeX[SELECTION_SLOT_COUNT]{}, m_fSelectionSlotSizeY[SELECTION_SLOT_COUNT]{};
	bool_t m_bSelectionSlotVisible[SELECTION_SLOT_COUNT]{};

	shared_ptr<CText> m_pTitleText = { nullptr };
	shared_ptr<CText> m_pTooltipText = { nullptr };
	shared_ptr<CHUD_Slot_Icon> m_pSlotItemIcons[SLOT_ICON_COUNT] = {};
	shared_ptr<CHUD_Slot_Icon> m_pSelectionIcons[SELECTION_SLOT_COUNT] = {};
	shared_ptr<CText> m_pSelectionTexts[SELECTION_SLOT_COUNT] = {};

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();
	HRESULT Bind_ShaderResources_Sub(shared_ptr<CTexture> pTextureCom, const float4x4_t& WorldMatrix, const float2_t& vUVOffset, const float2_t& vUVScale);

public:
	static unique_ptr<CEquip_Window> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
