#pragma once

#include "Client_Defines.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

/* 레벨 진입 시 지역명 타이틀. 잠시 표시된 뒤 서서히 사라진다. */
class CHUD_Title final : public CUIObject
{
public:
	typedef CUIObject::UIOBJECT_DESC HUD_TITLE_DESC;

private:
	CHUD_Title(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CHUD_Title();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Start_Fade();	/* 표시 + 페이드아웃 시작 (게임플레이 진입 시 호출) */
	void Set_UV(float2_t vOffset, float2_t vScale) { m_vUVOffset = vOffset; m_vUVScale = vScale; }	/* 툴에서 칸 선택용 */

private:
	shared_ptr<CShader>        m_pShaderCom   = { nullptr };
	shared_ptr<CTexture>       m_pTextureCom  = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };

private:
	bool_t m_isFading = { false };
	f32_t  m_fElapsed = { 0.f };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CHUD_Title> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
