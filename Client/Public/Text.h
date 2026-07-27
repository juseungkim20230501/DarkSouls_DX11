#pragma once

#include "Client_Defines.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CText final : public CUIObject
{
public:
	typedef struct tagTextDesc : public CUIObject::UIOBJECT_DESC
	{
		f32_t fScale = { 1.f };
		bool_t bFadeIn = { false };
		bool_t bCentered = { false };
	} TEXT_DESC;

public:
	static constexpr uint32_t PAGE_COUNT = 23;
	static const wchar_t* const s_PageNames[PAGE_COUNT];

private:
	CText(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CText();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_Text(const wstring_t& strText) { m_strText = strText; }
	void Set_Scale(f32_t fScale) { m_fScale = fScale; }
	void Set_Position(f32_t fX, f32_t fY) { m_fX = fX; m_fY = fY; }

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources(shared_ptr<CTexture> pTextureCom, const float4x4_t& WorldMatrix, const float2_t& vUVOffset, const float2_t& vUVScale);
	f32_t Compute_TextWidth() const;

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Pages[PAGE_COUNT] = {};

private:
	wstring_t m_strText = {};
	f32_t m_fScale = { 1.f };
	bool_t m_bFadeIn = { false };
	bool_t m_bCentered = { false };

public:
	static unique_ptr<CText> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
