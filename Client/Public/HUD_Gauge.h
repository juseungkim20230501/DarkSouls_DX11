#pragma once

#include "Client_Defines.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CHUD_Gauge final : public CUIObject
{
public:
	typedef struct tagHUDGaugeDesc : public CUIObject::UIOBJECT_DESC
	{
		float2_t vFillUVOffset = { 0.f, 0.f };
		float2_t vFillUVScale = { 1.f, 1.f };
		f32_t fFillRatio = { 1.f };
	} HUD_GAUGE_DESC;

private:
	CHUD_Gauge(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CHUD_Gauge();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_FillRatio(f32_t fFillRatio);

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Frame = { nullptr };
	shared_ptr<CTexture> m_pTextureCom_Fill = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };

private:
	float2_t m_vFillUVOffset = { 0.f, 0.f };
	float2_t m_vFillUVScale = { 1.f, 1.f };
	f32_t m_fFillRatio = { 1.f };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources_Fill();
	HRESULT Bind_ShaderResources_Frame();

public:
	static unique_ptr<CHUD_Gauge> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
