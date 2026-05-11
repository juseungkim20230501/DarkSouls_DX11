#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CShader final : public CComponent
{
private:
	CShader(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	
public:
	virtual ~CShader();

public:
	virtual HRESULT Initialize_Prototype(const tchar_t* pShaderFilePath);
	virtual HRESULT Initialize(void* pArg) override;

private:
	ComPtr<ID3DX11Effect> m_pEffect = { nullptr };

public:
	static unique_ptr<CShader> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const tchar_t* pShaderFilePath);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END