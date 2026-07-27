#pragma once

#include "Client_Defines.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

/* 레벨 진입 시 검은 전체화면에서 서서히 페이드인. 완료되면 콜백 실행(지역명 타이틀 표시용) */
class CHUD_Fade final : public CUIObject
{
public:
	typedef CUIObject::UIOBJECT_DESC HUD_FADE_DESC;

private:
	CHUD_Fade(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CHUD_Fade();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_OnComplete(function<void()> OnComplete) { m_OnComplete = OnComplete; }	/* 페이드인 완료 시 1회 실행 */

private:
	shared_ptr<CShader>        m_pShaderCom   = { nullptr };
	shared_ptr<CTexture>       m_pTextureCom  = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };

private:
	f32_t  m_fElapsed = { 0.f };
	bool_t m_bDone    = { false };
	function<void()> m_OnComplete = { nullptr };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CHUD_Fade> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
