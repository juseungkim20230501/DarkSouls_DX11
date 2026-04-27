#include "Transform.h"

CTransform::CTransform(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CComponent { pDevice, pContext }
{
}

CTransform::~CTransform()
{
}

HRESULT CTransform::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTransform::Initialize(void* pArg)
{
	if (pArg)
	{
		auto pDesc = static_cast<CTransform::TRANSFORM_DESC*>(pArg);

		m_fSpeedPerSec = pDesc->fSpeedPerSec;
		m_fRotaionPerSec = pDesc->fRotationPerSec;
	}

	return S_OK;
}

shared_ptr<CTransform> CTransform::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = shared_ptr<CTransform>(new CTransform(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created: CTransform");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CPrototype> CTransform::Clone(void* pArg)
{
	return nullptr;
}