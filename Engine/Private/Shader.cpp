#include "Shader.h"

CShader::CShader(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CComponent { pDevice ,pContext }
{
}

CShader::~CShader()
{
}

HRESULT CShader::Initialize_Prototype(const tchar_t* pShaderFilePath)
{
	return S_OK;
}

HRESULT CShader::Initialize(void* pArg)
{
	return S_OK;
}

unique_ptr<CShader> CShader::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const tchar_t* pShaderFilePath)
{
	auto pInstance = unique_ptr<CShader>(new CShader(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(pShaderFilePath)))
	{
		MSG_BOX("Failed to Created: CShader");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CPrototype> CShader::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CShader>(new CShader(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned: CShader");
		return nullptr;
	}

	return pInstance;
}