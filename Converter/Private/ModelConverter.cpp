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
	header.iNumMeshes    = m_pAIScene->mNumMeshes;
	header.iNumMaterials = m_pAIScene->mNumMaterials;
	header.eType         = eType;
	file.write(reinterpret_cast<const char*>(&header), sizeof(MODEL_HEADER));

	if (!Ready_Meshes(file))
		return false;

	if (!Ready_Materials(file, pFBXPath))
		return false;

	std::cout << "[Converter] Done: " << pOutPath << std::endl;
	std::cout << "  Meshes   : " << header.iNumMeshes << std::endl;
	std::cout << "  Materials: " << header.iNumMaterials << std::endl;

	return true;
}

bool CModelConverter::Ready_Meshes(std::ofstream& file)
{
	for (uint32_t i = 0; i < m_pAIScene->mNumMeshes; ++i)
	{
		const aiMesh* pAIMesh = m_pAIScene->mMeshes[i];

		MESH_HEADER meshHeader{};
		meshHeader.iNumVertices  = pAIMesh->mNumVertices;
		meshHeader.iNumIndices   = pAIMesh->mNumFaces * 3;
		meshHeader.iMaterialIndex = pAIMesh->mMaterialIndex;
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

bool CModelConverter::Ready_Materials(std::ofstream& file, const char* pFBXPath)
{
	// FBX 경로에서 스템만 바꿔 .mtd 경로 구성
	char szDrive[MAX_PATH]{}, szDir[MAX_PATH]{}, szFName[MAX_PATH]{};
	_splitpath_s(pFBXPath, szDrive, MAX_PATH, szDir, MAX_PATH, szFName, MAX_PATH, nullptr, 0);
	char szMTDPath[MAX_PATH]{};
	sprintf_s(szMTDPath, "%s%s%s.mtd", szDrive, szDir, szFName);

	// material index -> { diffuse, normal, specular, lightmap }
	// slot 순서: DIFFUSE=0, NORMAL=1, SPECULAR=2, EMISSIVE(lightmap)=3
	static const char* slotKeys[NUM_TEXTURE_TYPES] = { "diffuse", "normal", "specular", "lightmap" };

	map<uint32_t, array<string, NUM_TEXTURE_TYPES>> mtdMap;

	ifstream mtdFile(szMTDPath);
	if (mtdFile.is_open())
	{
		json j = json::parse(mtdFile, nullptr, false);
		if (!j.is_discarded())
		{
			for (auto& [key, val] : j.items())
			{
				uint32_t idx = static_cast<uint32_t>(stoul(key));
				for (uint32_t s = 0; s < NUM_TEXTURE_TYPES; ++s)
				{
					if (val.contains(slotKeys[s]))
						mtdMap[idx][s] = val[slotKeys[s]].get<string>();
				}
			}
		}
		std::cout << "[Converter] MTD loaded: " << szMTDPath << "  (" << mtdMap.size() << " entries)" << std::endl;
	}
	else
	{
		std::cout << "[Converter] No .mtd found, materials will have no textures." << std::endl;
	}

	for (uint32_t i = 0; i < m_pAIScene->mNumMaterials; ++i)
	{
		MATERIAL_HEADER matHeader{};

		auto it = mtdMap.find(i);
		if (it != mtdMap.end())
		{
			for (uint32_t s = 0; s < NUM_TEXTURE_TYPES; ++s)
				strcpy_s(matHeader.szTexturePaths[s], it->second[s].c_str());
		}

		file.write(reinterpret_cast<const char*>(&matHeader), sizeof(MATERIAL_HEADER));
	}

	return true;
}

}
