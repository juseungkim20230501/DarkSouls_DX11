#include "ModelConverter.h"

namespace Converter
{

bool CModelConverter::Convert(const char* pFBXPath, const char* pOutPath, MODEL eType)
{
	uint32_t iFlag = aiProcess_ConvertToLeftHanded | aiProcessPreset_TargetRealtime_Fast;

	if (MODEL::NONANIM == eType)
		iFlag |= aiProcess_PreTransformVertices;

	m_pAIScene = m_Importer.ReadFile(pFBXPath, iFlag);

	if (!m_pAIScene)
	{
		std::cerr << "[Converter] Failed to load FBX: " << pFBXPath << std::endl;
		return false;
	}

	std::ofstream file(pOutPath, std::ios::binary);
	if (!file.is_open())
	{
		std::cerr << "[Converter] Failed to open output file: " << pOutPath << std::endl;
		return false;
	}

	MODEL_HEADER header{};
	header.iNumMeshes = m_pAIScene->mNumMeshes;
	header.eType      = eType;
	file.write(reinterpret_cast<const char*>(&header), sizeof(MODEL_HEADER));

	if (!Ready_Meshes(file))
		return false;

	std::cout << "[Converter] Done: " << pOutPath << std::endl;
	std::cout << "  Meshes   : " << header.iNumMeshes << std::endl;
	std::cout << "  Materials: " << m_pAIScene->mNumMaterials << std::endl;
	std::cout << "  Embedded Textures: " << m_pAIScene->mNumTextures << std::endl;
	for (uint32_t i = 0; i < m_pAIScene->mNumTextures; ++i)
		std::cout << "    [" << i << "] " << m_pAIScene->mTextures[i]->mFilename.C_Str() << std::endl;

	for (uint32_t i = 0; i < m_pAIScene->mNumMaterials; ++i)
	{
		const aiMaterial* pMat = m_pAIScene->mMaterials[i];

		aiString strName;
		pMat->Get(AI_MATKEY_NAME, strName);
		std::cout << "  [" << i << "] " << strName.C_Str();

		static const std::pair<aiTextureType, const char*> texTypes[] = {
			{ aiTextureType_DIFFUSE,        "Diffuse"   },
			{ aiTextureType_NORMALS,        "Normal"    },
			{ aiTextureType_SPECULAR,       "Specular"  },
			{ aiTextureType_BASE_COLOR,     "BaseColor" },
			{ aiTextureType_UNKNOWN,        "Unknown"   },
		};

		bool bFound = false;
		for (auto& [type, name] : texTypes)
		{
			aiString strTex;
			if (AI_SUCCESS == pMat->GetTexture(type, 0, &strTex))
			{
				std::cout << "  " << name << ": " << strTex.C_Str();
				bFound = true;
			}
		}
		if (!bFound)
			std::cout << "  (no textures)";

		std::cout << std::endl;
	}

	return true;
}

bool CModelConverter::Ready_Meshes(std::ofstream& file)
{
	for (uint32_t i = 0; i < m_pAIScene->mNumMeshes; ++i)
	{
		const aiMesh* pAIMesh = m_pAIScene->mMeshes[i];

		MESH_HEADER meshHeader{};
		meshHeader.iNumVertices = pAIMesh->mNumVertices;
		meshHeader.iNumIndices  = pAIMesh->mNumFaces * 3;
		file.write(reinterpret_cast<const char*>(&meshHeader), sizeof(MESH_HEADER));

		for (uint32_t v = 0; v < pAIMesh->mNumVertices; ++v)
		{
			VTXMESH VertexMesh{};

			VertexMesh.vPosition = XMFLOAT3(pAIMesh->mVertices[v].x,  pAIMesh->mVertices[v].y,  pAIMesh->mVertices[v].z);
			VertexMesh.vNormal   = XMFLOAT3(pAIMesh->mNormals[v].x,   pAIMesh->mNormals[v].y,   pAIMesh->mNormals[v].z);

			if (pAIMesh->mTangents)
			{
				VertexMesh.vTangent  = XMFLOAT3(pAIMesh->mTangents[v].x,   pAIMesh->mTangents[v].y,   pAIMesh->mTangents[v].z);
				VertexMesh.vBinormal = XMFLOAT3(pAIMesh->mBitangents[v].x, pAIMesh->mBitangents[v].y, pAIMesh->mBitangents[v].z);
			}

			if (pAIMesh->mTextureCoords[0])
				VertexMesh.vTexcoord = XMFLOAT2(pAIMesh->mTextureCoords[0][v].x, pAIMesh->mTextureCoords[0][v].y);

			file.write(reinterpret_cast<const char*>(&VertexMesh), sizeof(VTXMESH));
		}

		for (uint32_t f = 0; f < pAIMesh->mNumFaces; ++f)
		{
			uint32_t idx[3] = {
				pAIMesh->mFaces[f].mIndices[0],
				pAIMesh->mFaces[f].mIndices[1],
				pAIMesh->mFaces[f].mIndices[2]
			};
			file.write(reinterpret_cast<const char*>(idx), sizeof(idx));
		}
	}

	return true;
}

}
