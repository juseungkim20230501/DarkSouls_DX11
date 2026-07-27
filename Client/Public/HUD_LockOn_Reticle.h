#pragma once

#include "Client_Defines.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CHUD_LockOn_Reticle final : public CUIObject
{
public:
	typedef struct tagHUDLockOnReticleDesc : public CUIObject::UIOBJECT_DESC
	{

	} HUD_LOCKON_RETICLE_DESC;

private:
	CHUD_LockOn_Reticle(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CHUD_LockOn_Reticle();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	/* 락온 대상의 화면 투영 위치 기준 오프셋(fX/fY)만큼 띄워서 배치 */
	void Set_Anchor(f32_t fX, f32_t fY);

private:
	shared_ptr<CShader>        m_pShaderCom  = { nullptr };
	shared_ptr<CTexture>       m_pTextureCom = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };

private:
	f32_t m_fAnchorX{}, m_fAnchorY{};

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CHUD_LockOn_Reticle> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
