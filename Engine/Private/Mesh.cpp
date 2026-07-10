#include "Mesh.h"
#include "Bone.h"
#include "Shader.h"

CMesh::CMesh(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CVIBuffer { pDevice, pContext }
{
}

CMesh::~CMesh()
{
}

HRESULT CMesh::Initialize_Prototype(MODEL eType, ifstream& file, fmatrix_t PreTransformMatrix)
{
#pragma region PUBLIC_DATA
	MESH_HEADER MeshHeader{};
	file.read(reinterpret_cast<char*>(&MeshHeader), sizeof(MESH_HEADER));

	strcpy_s(m_szName, MeshHeader.szName);
	m_iMaterialIndex = MeshHeader.iMaterialIndex;
	m_iNumBones      = MeshHeader.iNumBones;
	m_iVertexStride      = (MODEL::ANIM == eType) ? sizeof(VTXANIMMESH)
	                     : (MODEL::MAP  == eType) ? sizeof(VTXMAPMESH)
	                     : sizeof(VTXMESH);
	m_iNumVertices       = MeshHeader.iNumVertices;
	m_iIndexStride       = sizeof(uint32_t);
	m_iNumIndices        = MeshHeader.iNumIndices;
	m_iNumVertexBuffers  = 1;
	m_eIndexFormat       = DXGI_FORMAT_R32_UINT;
	m_ePrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
#pragma endregion

#pragma region VERTEX_BUFFER
	HRESULT hr = (MODEL::ANIM == eType) ? Ready_VertexBuffer_Anim(file)
	           : (MODEL::MAP  == eType) ? Ready_VertexBuffer_Map(file, PreTransformMatrix)
	           : Ready_VertexBuffer_NonAnim(file, PreTransformMatrix);

	if (FAILED(hr))
		return E_FAIL;
#pragma endregion

#pragma region INDEX_BUFFER
	D3D11_BUFFER_DESC IBDesc{};
	IBDesc.ByteWidth           = m_iIndexStride * m_iNumIndices;
	IBDesc.Usage               = D3D11_USAGE_DEFAULT;
	IBDesc.BindFlags           = D3D11_BIND_INDEX_BUFFER;
	IBDesc.StructureByteStride = m_iIndexStride;

	unique_ptr<uint32_t[]> pIndices = make_unique<uint32_t[]>(m_iNumIndices);
	file.read(reinterpret_cast<char*>(pIndices.get()), sizeof(uint32_t) * m_iNumIndices);

	D3D11_SUBRESOURCE_DATA IBData{};
	IBData.pSysMem = pIndices.get();

	if (FAILED(m_pDevice->CreateBuffer(&IBDesc, &IBData, &m_pIB)))
		return E_FAIL;
#pragma endregion

	return S_OK;
}

HRESULT CMesh::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CMesh::Bind_BoneMatrices(shared_ptr<CShader> pShader, const char_t* pConstantName, const vector<shared_ptr<CBone>>& Bones)
{
	ZeroMemory(m_BoneMatrices, sizeof(float4x4_t) * 512);

	for (uint32_t i = 0; i < m_iNumBones; ++i)
	{
		XMStoreFloat4x4(&m_BoneMatrices[i],
			XMLoadFloat4x4(&m_OffsetMatrices[i]) *
			Bones[m_BoneIndices[i]]->Get_CombinedTransformationMatrix());
	}

	return pShader->Bind_Matrices(pConstantName, m_BoneMatrices, m_iNumBones);
}

HRESULT CMesh::Ready_VertexBuffer_NonAnim(ifstream& file, fmatrix_t PreTransformMatrix)
{
	D3D11_BUFFER_DESC VBDesc{};
	VBDesc.ByteWidth           = m_iVertexStride * m_iNumVertices;
	VBDesc.Usage               = D3D11_USAGE_DEFAULT;
	VBDesc.BindFlags           = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.StructureByteStride = m_iVertexStride;

	unique_ptr<VTXMESH[]> pVertices = make_unique<VTXMESH[]>(m_iNumVertices);
	file.read(reinterpret_cast<char*>(pVertices.get()), sizeof(VTXMESH) * m_iNumVertices);

	for (uint32_t i = 0; i < m_iNumVertices; ++i)
	{
		XMStoreFloat3(&pVertices[i].vPosition,
			XMVector3TransformCoord(XMLoadFloat3(&pVertices[i].vPosition), PreTransformMatrix));
		XMStoreFloat3(&pVertices[i].vNormal,
			XMVector3TransformNormal(XMLoadFloat3(&pVertices[i].vNormal), PreTransformMatrix));
		XMStoreFloat3(&pVertices[i].vTangent,
			XMVector3TransformNormal(XMLoadFloat3(&pVertices[i].vTangent), PreTransformMatrix));
		XMStoreFloat3(&pVertices[i].vBinormal,
			XMVector3TransformNormal(XMLoadFloat3(&pVertices[i].vBinormal), PreTransformMatrix));
	}

	D3D11_SUBRESOURCE_DATA VBData{};
	VBData.pSysMem = pVertices.get();

	return m_pDevice->CreateBuffer(&VBDesc, &VBData, &m_pVB);
}

HRESULT CMesh::Ready_VertexBuffer_Map(ifstream& file, fmatrix_t PreTransformMatrix)
{
	D3D11_BUFFER_DESC VBDesc{};
	VBDesc.ByteWidth           = m_iVertexStride * m_iNumVertices;
	VBDesc.Usage               = D3D11_USAGE_DEFAULT;
	VBDesc.BindFlags           = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.StructureByteStride = m_iVertexStride;

	unique_ptr<VTXMAPMESH[]> pVertices = make_unique<VTXMAPMESH[]>(m_iNumVertices);
	file.read(reinterpret_cast<char*>(pVertices.get()), sizeof(VTXMAPMESH) * m_iNumVertices);

	for (uint32_t i = 0; i < m_iNumVertices; ++i)
	{
		XMStoreFloat3(&pVertices[i].vPosition,
			XMVector3TransformCoord(XMLoadFloat3(&pVertices[i].vPosition), PreTransformMatrix));
		XMStoreFloat3(&pVertices[i].vNormal,
			XMVector3TransformNormal(XMLoadFloat3(&pVertices[i].vNormal), PreTransformMatrix));
		XMStoreFloat3(&pVertices[i].vTangent,
			XMVector3TransformNormal(XMLoadFloat3(&pVertices[i].vTangent), PreTransformMatrix));
		XMStoreFloat3(&pVertices[i].vBinormal,
			XMVector3TransformNormal(XMLoadFloat3(&pVertices[i].vBinormal), PreTransformMatrix));
	}

	D3D11_SUBRESOURCE_DATA VBData{};
	VBData.pSysMem = pVertices.get();

	return m_pDevice->CreateBuffer(&VBDesc, &VBData, &m_pVB);
}

HRESULT CMesh::Ready_VertexBuffer_Anim(ifstream& file)
{
	m_BoneIndices.resize(m_iNumBones);
	m_OffsetMatrices.resize(m_iNumBones);

	for (uint32_t i = 0; i < m_iNumBones; ++i)
	{
		int32_t    iTotalBoneIndex{};
		float4x4_t OffsetMatrix{};
		file.read(reinterpret_cast<char*>(&iTotalBoneIndex), sizeof(int32_t));
		file.read(reinterpret_cast<char*>(&OffsetMatrix),    sizeof(float4x4_t));
		m_BoneIndices[i]    = static_cast<uint32_t>(iTotalBoneIndex);
		m_OffsetMatrices[i] = OffsetMatrix;
	}

	D3D11_BUFFER_DESC VBDesc{};
	VBDesc.ByteWidth           = m_iVertexStride * m_iNumVertices;
	VBDesc.Usage               = D3D11_USAGE_DEFAULT;
	VBDesc.BindFlags           = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.StructureByteStride = m_iVertexStride;

	unique_ptr<VTXANIMMESH[]> pVertices = make_unique<VTXANIMMESH[]>(m_iNumVertices);
	file.read(reinterpret_cast<char*>(pVertices.get()), sizeof(VTXANIMMESH) * m_iNumVertices);

	D3D11_SUBRESOURCE_DATA VBData{};
	VBData.pSysMem = pVertices.get();

	return m_pDevice->CreateBuffer(&VBDesc, &VBData, &m_pVB);
}

shared_ptr<CMesh> CMesh::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, MODEL eType, ifstream& file, fmatrix_t PreTransformMatrix)
{
	auto pInstance = shared_ptr<CMesh>(new CMesh(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(eType, file, PreTransformMatrix)))
	{
		MSG_BOX("Failed to Created: CMesh");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CPrototype> CMesh::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CMesh>(new CMesh(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned: CMesh");
		return nullptr;
	}

	return pInstance;
}
