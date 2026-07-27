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
class CEquip_Window;

class CMenu final : public CUIObject
{
public:
	typedef struct tagMenuDesc : public CUIObject::UIOBJECT_DESC
	{
		f32_t fInvenIconX, fInvenIconY, fInvenIconSizeX, fInvenIconSizeY;
		f32_t fEquipIconX, fEquipIconY, fEquipIconSizeX, fEquipIconSizeY;
	} MENU_DESC;

private:
	CMenu(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CMenu();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_InvenIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_EquipIconRect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_Visible(bool_t bVisible);
	void Set_TooltipText(shared_ptr<CText> pTooltipText) { m_pTooltipText = pTooltipText; }
	void Set_EquipWindowFrame(shared_ptr<CEquip_Window> pEquipWindowFrame);

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();
	HRESULT Bind_ShaderResources_Icon(shared_ptr<CTexture> pTextureCom, const float4x4_t& WorldMatrix, const float2_t& vUVOffset, const float2_t& vUVScale);
	void Show_EquipWindow(bool_t bShow);

private:
	bool_t Check_Hover(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Frame = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Inven_Icon = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Equip_Icon = { nullptr };

private:
	f32_t m_fInvenIconX{}, m_fInvenIconY{}, m_fInvenIconSizeX{}, m_fInvenIconSizeY{};
	f32_t m_fEquipIconX{}, m_fEquipIconY{}, m_fEquipIconSizeX{}, m_fEquipIconSizeY{};
	bool_t m_bInvenIconHover = { false };
	bool_t m_bEquipIconHover = { false };
	bool_t m_bPrevEquipClickDown = { false };
	bool_t m_bEquipWindowOpen = { false };
	shared_ptr<CText> m_pTooltipText = { nullptr };
	shared_ptr<CEquip_Window> m_pEquipWindowFrame = { nullptr };

public:
	static unique_ptr<CMenu> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
