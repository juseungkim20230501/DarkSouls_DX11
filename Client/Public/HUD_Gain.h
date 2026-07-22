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

class CHUD_Gain final : public CUIObject
{
public:
	typedef struct tagHUDGainDesc : public CUIObject::UIOBJECT_DESC
	{
		f32_t fIconX{}, fIconY{}, fIconSize{};
		f32_t fNameX{}, fNameY{};
		f32_t fCountX{}, fCountY{};
	} HUD_GAIN_DESC;

private:
	CHUD_Gain(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CHUD_Gain();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	/* 아이템 획득 알림을 띄우고 일정 시간 후 자동으로 숨김 */
	void Show(ITEM_ID eItemID, int32_t iCount);
	void Set_IconRect(f32_t fX, f32_t fY, f32_t fSize);
	void Set_NamePosition(f32_t fX, f32_t fY);
	void Set_CountPosition(f32_t fX, f32_t fY);

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Frame = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };
	shared_ptr<CHUD_Slot_Icon> m_pIconCom = { nullptr };
	shared_ptr<CText> m_pNameTextCom = { nullptr };
	shared_ptr<CText> m_pCountTextCom = { nullptr };

private:
	f32_t m_fShowTimer = { 0.f };
	f32_t m_fIconX{}, m_fIconY{}, m_fIconSize{};
	f32_t m_fNameX{}, m_fNameY{};
	f32_t m_fCountX{}, m_fCountY{};

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CHUD_Gain> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
