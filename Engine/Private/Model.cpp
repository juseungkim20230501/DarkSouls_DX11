#include "Model.h"

#include "Mesh.h"
#include "Material.h"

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
	, m_iNumMaterials { Prototype.m_iNumMaterials }
	, m_Materials { Prototype.m_Materials }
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
	m_iNumMaterials = ModelHeader.iNumMaterials;
	m_eType = ModelHeader.eType;

	XMStoreFloat4x4(&m_PreTransformMatrix, PreTransformMatrix);

	if (FAILED(Ready_Meshes(file)))
		return E_FAIL;

	if (FAILED(Ready_Materials(file, pModelFilePath)))
		return E_FAIL;

	return S_OK;
}

HRESULT CModel::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CModel::Render(uint32_t iMeshIndex)
{
	if (FAILED(m_Meshes[iMeshIndex]->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_Meshes[iMeshIndex]->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CModel::Bind_Material(shared_ptr<class CShader> pShader, const char_t* pConstantName, uint32_t iMeshIndex, TEXTURE eType, uint32_t iTextureIndex)
{
	uint32_t iMaterialIndex = m_Meshes[iMeshIndex]->Get_MaterialIndex();

	if (iMaterialIndex >= m_iNumMaterials)
		return E_FAIL;

	return m_Materials[iMaterialIndex]->Bind_Material(pShader, pConstantName, eType, iTextureIndex);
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

HRESULT CModel::Ready_Materials(ifstream& file, const char_t* pModelFilePath)
{
	for (uint32_t i = 0; i < m_iNumMaterials; ++i)
	{
		auto pMaterial = CMaterial::Create(m_pDevice, m_pContext, file, pModelFilePath);

		if (!pMaterial)
			return E_FAIL;

		m_Materials.push_back(pMaterial);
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