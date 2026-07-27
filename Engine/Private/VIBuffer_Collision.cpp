#include "VIBuffer_Collision.h"

CVIBuffer_Collision::CVIBuffer_Collision(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CVIBuffer { pDevice, pContext }
{
}

CVIBuffer_Collision::~CVIBuffer_Collision()
{
}

HRESULT CVIBuffer_Collision::Initialize_Prototype(const VTXPOS* pVertices, uint32_t iNumVertices)
{
#pragma region PUBLIC_DATA
	m_iVertexStride = sizeof(VTXPOS);
	m_iNumVertices = iNumVertices;
	m_iIndexStride = sizeof(uint32_t);
	m_iNumIndices = iNumVertices;
	m_iNumVertexBuffers = 1;
	m_eIndexFormat = DXGI_FORMAT_R32_UINT;
	m_ePrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
#pragma endregion

#pragma region VERTEX_BUFFER
	D3D11_BUFFER_DESC		VertexBufferDesc{};
	VertexBufferDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
	VertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
	VertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	VertexBufferDesc.CPUAccessFlags = 0;
	VertexBufferDesc.MiscFlags = 0;
	VertexBufferDesc.StructureByteStride = m_iVertexStride;

	D3D11_SUBRESOURCE_DATA			VertexInitialData{};
	VertexInitialData.pSysMem = pVertices;

	if (FAILED(m_pDevice->CreateBuffer(&VertexBufferDesc, &VertexInitialData, &m_pVB)))
		return E_FAIL;

#pragma endregion

#pragma region INDEX_BUFFER
	D3D11_BUFFER_DESC		IndexBufferDesc{};
	IndexBufferDesc.ByteWidth = m_iIndexStride * m_iNumIndices;
	IndexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
	IndexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	IndexBufferDesc.CPUAccessFlags = 0;
	IndexBufferDesc.MiscFlags = 0;
	IndexBufferDesc.StructureByteStride = m_iIndexStride;

	unique_ptr<uint32_t[]>		pIndices = make_unique<uint32_t[]>(m_iNumIndices);
	for (uint32_t i = 0; i < m_iNumIndices; ++i)
		pIndices[i] = i;

	D3D11_SUBRESOURCE_DATA			IndexInitialData{};
	IndexInitialData.pSysMem = pIndices.get();

	if (FAILED(m_pDevice->CreateBuffer(&IndexBufferDesc, &IndexInitialData, &m_pIB)))
		return E_FAIL;

#pragma endregion

	return S_OK;
}

HRESULT CVIBuffer_Collision::Initialize(void* pArg)
{
	return S_OK;
}

unique_ptr<CVIBuffer_Collision> CVIBuffer_Collision::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const VTXPOS* pVertices, uint32_t iNumVertices)
{
	auto pInstance = unique_ptr<CVIBuffer_Collision>(new CVIBuffer_Collision(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(pVertices, iNumVertices)))
	{
		MSG_BOX("Failed to Created : CVIBuffer_Collision");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CPrototype> CVIBuffer_Collision::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CVIBuffer_Collision>(new CVIBuffer_Collision(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned: CVIBuffer_Collision");
		return nullptr;
	}

	return pInstance;
}
