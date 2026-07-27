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

class CHUD_Slot_Icon final : public CUIObject
{
public:
	typedef struct tagHUDSlotIconDesc : public CUIObject::UIOBJECT_DESC
	{
		function<void()> OnClick = { nullptr };
	} HUD_SLOT_ICON_DESC;

private:
	CHUD_Slot_Icon(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CHUD_Slot_Icon();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_Item(ITEM_ID eItemID);
	void Set_OnClick(function<void()> OnClick) { m_OnClick = OnClick; }
	void Set_Label(const wchar_t* pName, int32_t iCount);

private:
	enum class ICON_ATLAS : uint8_t { ICON00, ICON20, ICON11 };

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Icon00 = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Icon20 = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Icon11 = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };
	shared_ptr<CText> m_pLabelText = { nullptr };

private:
	ITEM_ID m_eItemID = { ITEM_ID::END };
	ICON_ATLAS m_eIconAtlas = { ICON_ATLAS::ICON00 };
	function<void()> m_OnClick = { nullptr };
	bool_t m_bPrevClickDown = { false };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CHUD_Slot_Icon> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
