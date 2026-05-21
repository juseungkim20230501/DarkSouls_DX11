#pragma once

#include "Client_Defines.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CSequence_Loading final : public CUIObject
{
public:
	typedef struct tagSequenceLoadingDesc : public CUIObject::UIOBJECT_DESC
	{
		uint32_t iNumRows;
		uint32_t iNumCols;
	} SEQUENCE_LOADING_DESC;

private:
	CSequence_Loading(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CSequence_Loading();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	shared_ptr<CTexture> m_pTextureCom = { nullptr };
	shared_ptr<CVIBuffer_Rect> m_pVIBufferCom = { nullptr };

private:
	uint32_t m_iCurFrame = {}, m_iMaxFrame = {};
	uint32_t m_iNumCols = {}, m_iNumRows = {};
	f32_t   m_fFrameAcc = {};
	f32_t   m_fFrameSpeed = {};

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

private:
	void Update_Frame(f32_t fTimeDelta);

public:
	static unique_ptr<CSequence_Loading> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END