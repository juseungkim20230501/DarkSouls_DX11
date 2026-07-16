#include "VIBuffer_Instance_Point.h"

#include "GameInstance.h"

CVIBuffer_Instance_Point::CVIBuffer_Instance_Point(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CVIBuffer_Instance { pDevice, pContext }
{
}

CVIBuffer_Instance_Point::~CVIBuffer_Instance_Point()
{
}

HRESULT CVIBuffer_Instance_Point::Initialize_Prototype(INSTANCE_DESC* pArg)
{
	auto pDesc = static_cast<CVIBuffer_Instance_Point::INSTANCE_PARTICLE_DESC*>(pArg);

#pragma region PUBLIC_DATA
	m_iVertexStride = sizeof(VTXPOS);
	m_iNumVertices = 1;
	m_iIndexStride = 0;
	m_iNumIndices = 0;
	m_iNumVertexBuffers = 2;
	m_eIndexFormat = DXGI_FORMAT_R16_UINT;
	m_ePrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_POINTLIST;
	m_iNumInstances = pDesc->iNumInstance;
	m_iNumIndexPerInstance = m_iNumIndices;
	m_iVertexInstanceStride = sizeof(VTXINSTANCE_PARTICLE);
#pragma endregion

#pragma region VERTEX_BUFFER
	D3D11_BUFFER_DESC VertexBufferDesc{};
	VertexBufferDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
	VertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
	VertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	VertexBufferDesc.CPUAccessFlags = 0;
	VertexBufferDesc.MiscFlags = 0;
	VertexBufferDesc.StructureByteStride = m_iVertexStride;

	unique_ptr<VTXPOS[]> pVertices = make_unique<VTXPOS[]>(m_iNumVertices);

	D3D11_SUBRESOURCE_DATA VertexInitialData{};
	VertexInitialData.pSysMem = pVertices.get();

	if (FAILED(m_pDevice->CreateBuffer(&VertexBufferDesc, &VertexInitialData, &m_pVB)))
		return E_FAIL;

#pragma endregion

#pragma region INSTANCE_BUFFER
	m_InstanceBufferDesc.ByteWidth = m_iVertexInstanceStride * m_iNumInstances;
	m_InstanceBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	m_InstanceBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	m_InstanceBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	m_InstanceBufferDesc.MiscFlags = 0;
	m_InstanceBufferDesc.StructureByteStride = m_iVertexInstanceStride;

	m_pInstances = shared_ptr<VTXINSTANCE_PARTICLE[]>(new VTXINSTANCE_PARTICLE[m_iNumInstances]);
	m_pSpeeds = shared_ptr<f32_t[]>(new f32_t[m_iNumInstances]);
	m_isLoop = pDesc->isLoop;

	m_vPivot = pDesc->vPivot;

	for (uint32_t i = 0; i < m_iNumInstances; i++)
	{
		f32_t fSize = CGameInstance::Get().Random(pDesc->vSize.x, pDesc->vSize.y);
		m_pSpeeds[i] = CGameInstance::Get().Random(pDesc->vSpeed.x, pDesc->vSpeed.y);

		XMStoreFloat4(&m_pInstances[i].vRight, XMVectorSet(1.f, 0.f, 0.f, 0.f) * fSize);
		XMStoreFloat4(&m_pInstances[i].vUp, XMVectorSet(0.f, 1.f, 0.f, 0.f) * fSize);
		XMStoreFloat4(&m_pInstances[i].vLook, XMVectorSet(0.f, 0.f, 1.f, 0.f) * fSize);

		m_pInstances[i].vTranslation = float4_t(
			CGameInstance::Get().Random(pDesc->vCenter.x - pDesc->vRange.x * 0.5f, pDesc->vCenter.x + pDesc->vRange.x * 0.5f),
			CGameInstance::Get().Random(pDesc->vCenter.y - pDesc->vRange.y * 0.5f, pDesc->vCenter.y + pDesc->vRange.y * 0.5f),
			CGameInstance::Get().Random(pDesc->vCenter.z - pDesc->vRange.z * 0.5f, pDesc->vCenter.z + pDesc->vRange.z * 0.5f),
			1.f);

		m_pInstances[i].vLifeTime = float2_t(0.f, CGameInstance::Get().Random(pDesc->vLifeTime.x, pDesc->vLifeTime.y));
	}

#pragma endregion

	return S_OK;
}

HRESULT CVIBuffer_Instance_Point::Initialize(void* pArg)
{
	D3D11_SUBRESOURCE_DATA InstanceInitialData{};
	InstanceInitialData.pSysMem = m_pInstances.get();

	if (FAILED(m_pDevice->CreateBuffer(&m_InstanceBufferDesc, &InstanceInitialData, &m_pVBInstance)))
		return E_FAIL;

	return S_OK;
}

HRESULT CVIBuffer_Instance_Point::Render()
{
	m_pContext->DrawInstanced(1, m_iNumInstances, 0, 0);

	return S_OK;
}

HRESULT CVIBuffer_Instance_Point::Bind_Resources()
{
	ID3D11Buffer* pVertexBuffers[] =
	{
		m_pVB.Get(),
		m_pVBInstance.Get()
	};

	uint32_t iVertexStrides[] =
	{
		m_iVertexStride,
		m_iVertexInstanceStride
	};

	uint32_t iOffsets[] =
	{
		0,
		0
	};

	m_pContext->IASetVertexBuffers(0, m_iNumVertexBuffers, pVertexBuffers, iVertexStrides, iOffsets);
	m_pContext->IASetPrimitiveTopology(m_ePrimitiveTopology);

	return S_OK;
}

unique_ptr<CVIBuffer_Instance_Point> CVIBuffer_Instance_Point::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, INSTANCE_DESC* pArg)
{
	auto pInstance = unique_ptr<CVIBuffer_Instance_Point>(new CVIBuffer_Instance_Point(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(pArg)))
	{
		MSG_BOX("Failed to Created: CVIBuffer_Instance_Point");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CPrototype> CVIBuffer_Instance_Point::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CVIBuffer_Instance_Point>(new CVIBuffer_Instance_Point(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned: CVIBuffer_Instance_Point");
		return nullptr;
	}

	return pInstance;
}