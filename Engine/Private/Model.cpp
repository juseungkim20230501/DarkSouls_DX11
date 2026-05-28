#include "Model.h"

#include "Mesh.h"

CModel::CModel(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CComponent { pDevice, pContext }
{
}

CModel::CModel(const CModel& Prototype)
	: CComponent { Prototype }
	, m_eType { Prototype.m_eType }
	, m_iNumMeshes { Prototype.m_iNumMeshes }
	, m_Meshes { Prototype.m_Meshes }
	, m_PreTransformMatrix { Prototype.m_PreTransformMatrix }
{
}

CModel::~CModel()
{
}

HRESULT CModel::Initialize_Prototype(const char_t* pModelFilePath, fmatrix_t PreTransformMatrix)
{
	ifstream file(pModelFilePath, ios::binary);
	if (!file.is_open())
		return E_FAIL;

	MODEL_HEADER ModelHeader{};
	file.read(reinterpret_cast<char*>(&ModelHeader), sizeof(MODEL_HEADER));

	m_iNumMeshes = ModelHeader.iNumMeshes;
	m_eType = ModelHeader.eType;

	XMStoreFloat4x4(&m_PreTransformMatrix, PreTransformMatrix);

	if (FAILED(Ready_Meshes(file)))
		return E_FAIL;

	return S_OK;
}

HRESULT CModel::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CModel::Render()
{
	for (uint32_t i = 0; i < m_iNumMeshes; ++i)
	{
		if (FAILED(m_Meshes[i]->Bind_Resources()))
			return E_FAIL;

		if (FAILED(m_Meshes[i]->Render()))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CModel::Ready_Meshes(ifstream& file)
{
	for (uint32_t i = 0; i < m_iNumMeshes; ++i)
	{
		auto pMesh = CMesh::Create(m_pDevice, m_pContext, file, XMLoadFloat4x4(&m_PreTransformMatrix));

		if (!pMesh)
			return E_FAIL;

		m_Meshes.push_back(pMesh);
	}

	return S_OK;
}

unique_ptr<CModel> CModel::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix)
{
	auto pInstance = unique_ptr<CModel>(new CModel(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(pModelFilePath, PreTransformMatrix)))
	{
		MSG_BOX("Failed to Created: CModel");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CPrototype> CModel::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CPrototype>(new CModel(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned: CModel");
		return nullptr;
	}

	return pInstance;
}