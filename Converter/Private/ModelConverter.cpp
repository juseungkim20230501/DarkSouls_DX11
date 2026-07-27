#include "ModelConverter.h"

namespace Converter
{

/* ------------------------------------------------------------------ */
/*  파일 내부 헬퍼                                                      */
/* ------------------------------------------------------------------ */

struct AnimData
{
	ANIMATION_HEADER                                               header;
	std::vector<std::pair<CHANNEL_HEADER, std::vector<KEYFRAME>>> channels;
};

// aiScene 하나에서 애니메이션 데이터 수집 (이름이 비면 pStemName 사용)
static void CollectAnimsFromScene(const aiScene* pScene, const char* pStemName, std::vector<AnimData>& out)
{
	for (uint32_t a = 0; a < pScene->mNumAnimations; ++a)
	{
		const aiAnimation* pAIAnim = pScene->mAnimations[a];

		AnimData animData;
		if (pAIAnim->mName.length > 0)
			strcpy_s(animData.header.szName, pAIAnim->mName.C_Str());
		else
			strcpy_s(animData.header.szName, pStemName);

		animData.header.fDuration      = static_cast<float>(pAIAnim->mDuration);
		animData.header.fTickPerSecond = static_cast<float>(pAIAnim->mTicksPerSecond > 0.0 ? pAIAnim->mTicksPerSecond : 25.0);
		animData.header.iNumChannels   = pAIAnim->mNumChannels;

		for (uint32_t c = 0; c < pAIAnim->mNumChannels; ++c)
		{
			const aiNodeAnim* pCh = pAIAnim->mChannels[c];

			CHANNEL_HEADER chanHeader{};
			strcpy_s(chanHeader.szName, pCh->mNodeName.C_Str());

			uint32_t iNumKeys        = (max)(pCh->mNumPositionKeys, (max)(pCh->mNumRotationKeys, pCh->mNumScalingKeys));
			chanHeader.iNumKeyFrames = iNumKeys;

			XMFLOAT3 vScale{};
			XMFLOAT4 vRotation{};
			XMFLOAT3 vTranslation{};

			std::vector<KEYFRAME> keyframes(iNumKeys);
			for (uint32_t k = 0; k < iNumKeys; ++k)
			{
				KEYFRAME kf{};

				if (k < pCh->mNumScalingKeys)
				{
					memcpy(&vScale, &pCh->mScalingKeys[k].mValue, sizeof(XMFLOAT3));
					kf.fTrackPosition = static_cast<float>(pCh->mScalingKeys[k].mTime);
				}
				if (k < pCh->mNumRotationKeys)
				{
					vRotation.x = pCh->mRotationKeys[k].mValue.x;
					vRotation.y = pCh->mRotationKeys[k].mValue.y;
					vRotation.z = pCh->mRotationKeys[k].mValue.z;
					vRotation.w = pCh->mRotationKeys[k].mValue.w;
					kf.fTrackPosition = static_cast<float>(pCh->mRotationKeys[k].mTime);
				}
				if (k < pCh->mNumPositionKeys)
				{
					memcpy(&vTranslation, &pCh->mPositionKeys[k].mValue, sizeof(XMFLOAT3));
					kf.fTrackPosition = static_cast<float>(pCh->mPositionKeys[k].mTime);
				}

				kf.vScale       = vScale;
				kf.vRotation    = vRotation;
				kf.vTranslation = vTranslation;
				keyframes[k]    = kf;
			}

			animData.channels.push_back({ chanHeader, std::move(keyframes) });
		}

		out.push_back(std::move(animData));
	}
}

// 폴더 안 모든 FBX에서 애니메이션 수집
static void CollectAnimsFromFolder(const char* pFolderPath, std::vector<AnimData>& out)
{
	namespace fs = std::filesystem;

	for (auto& entry : fs::directory_iterator(pFolderPath))
	{
		auto ext = entry.path().extension().string();
		if (ext != ".fbx" && ext != ".FBX")
			continue;

		Assimp::Importer importer;
		const aiScene* pScene = importer.ReadFile(entry.path().string(), aiProcess_ConvertToLeftHanded);

		if (!pScene || pScene->mNumAnimations == 0)
		{
			std::cout << "[Converter] Skip (no anim): " << entry.path().filename() << std::endl;
			continue;
		}

		std::string stem = entry.path().stem().string();
		CollectAnimsFromScene(pScene, stem.c_str(), out);

		std::cout << "[Converter] Anim loaded: " << entry.path().filename()
			<< "  anims=" << pScene->mNumAnimations << std::endl;
	}
}

static void WriteAnimations(std::ofstream& file, const std::vector<AnimData>& anims)
{
	for (const auto& anim : anims)
	{
		file.write(reinterpret_cast<const char*>(&anim.header), sizeof(ANIMATION_HEADER));
		for (const auto& [chanHeader, keyframes] : anim.channels)
		{
			file.write(reinterpret_cast<const char*>(&chanHeader), sizeof(CHANNEL_HEADER));
			file.write(reinterpret_cast<const char*>(keyframes.data()), sizeof(KEYFRAME) * keyframes.size());
		}
	}
}

/* ------------------------------------------------------------------ */
/*  CModelConverter                                                    */
/* ------------------------------------------------------------------ */

bool CModelConverter::Convert(const char* pFBXPath, const char* pOutPath, MODEL eType, const char* pAnimFolderPath)
{
	uint32_t iFlag = aiProcess_ConvertToLeftHanded | aiProcessPreset_TargetRealtime_Fast;

	if (MODEL::ANIM != eType)
		iFlag |= aiProcess_PreTransformVertices;

	m_pAIScene = m_Importer.ReadFile(pFBXPath, iFlag);

	if (!m_pAIScene)
	{
		std::cerr << "[Converter] Failed to load FBX: " << pFBXPath << std::endl;
		return false;
	}

	// 애니메이션 수집 (ANIM 타입만)
	std::vector<AnimData> allAnims;
	if (MODEL::ANIM == eType)
	{
		namespace fs = std::filesystem;
		std::string stem = fs::path(pFBXPath).stem().string();
		CollectAnimsFromScene(m_pAIScene, stem.c_str(), allAnims);

		if (pAnimFolderPath)
			CollectAnimsFromFolder(pAnimFolderPath, allAnims);
	}

	std::ofstream file(pOutPath, std::ios::binary);
	if (!file.is_open())
	{
		std::cerr << "[Converter] Failed to open output file: " << pOutPath << std::endl;
		return false;
	}

	// 본 수집
	std::vector<BONE_HEADER> bones;
	if (MODEL::ANIM == eType)
		GatherNodes(m_pAIScene->mRootNode, -1, bones);

	// 헤더 기록
	MODEL_HEADER header{};
	header.iNumMeshes     = m_pAIScene->mNumMeshes;
	header.iNumMaterials  = m_pAIScene->mNumMaterials;
	header.iNumBones      = static_cast<uint32_t>(bones.size());
	header.iNumAnimations = static_cast<uint32_t>(allAnims.size());
	header.eType          = eType;
	file.write(reinterpret_cast<const char*>(&header), sizeof(MODEL_HEADER));

	for (const auto& bone : bones)
		file.write(reinterpret_cast<const char*>(&bone), sizeof(BONE_HEADER));

	if (!Ready_Meshes(file, eType, bones))
		return false;

	if (!Ready_Materials(file, pFBXPath, eType))
		return false;

	WriteAnimations(file, allAnims);

	std::cout << "[Converter] Done: " << pOutPath << std::endl;
	std::cout << "  Bones      : " << header.iNumBones      << std::endl;
	std::cout << "  Meshes     : " << header.iNumMeshes     << std::endl;
	std::cout << "  Materials  : " << header.iNumMaterials  << std::endl;
	std::cout << "  Animations : " << header.iNumAnimations << std::endl;

	return true;
}

bool CModelConverter::Ready_Meshes(std::ofstream& file, MODEL eType, const std::vector<BONE_HEADER>& bones)
{
	for (uint32_t i = 0; i < m_pAIScene->mNumMeshes; ++i)
	{
		const aiMesh* pAIMesh = m_pAIScene->mMeshes[i];

		// ANIM: 메쉬별 콤팩트 본 리스트 빌드 (iTotalBoneIndex + OffsetMatrix)
		struct MeshBoneEntry { int32_t iTotalBoneIndex; XMFLOAT4X4 OffsetMatrix; };
		std::vector<MeshBoneEntry> meshBones;

		if (MODEL::ANIM == eType)
		{
			for (uint32_t b = 0; b < pAIMesh->mNumBones; ++b)
			{
				const aiBone* pAIBone = pAIMesh->mBones[b];

				int32_t iTotalBoneIndex = -1;
				for (int32_t k = 0; k < (int32_t)bones.size(); ++k)
				{
					if (strcmp(bones[k].szName, pAIBone->mName.C_Str()) == 0)
					{
						iTotalBoneIndex = k;
						break;
					}
				}

				XMFLOAT4X4 OffsetMatrix{};
				memcpy(&OffsetMatrix, &pAIBone->mOffsetMatrix, sizeof(XMFLOAT4X4));
				XMStoreFloat4x4(&OffsetMatrix, XMMatrixTranspose(XMLoadFloat4x4(&OffsetMatrix)));

				meshBones.push_back({ iTotalBoneIndex, OffsetMatrix });
			}

			// 본이 없는 메쉬는 동명 노드에 identity offset으로 붙임
			if (meshBones.empty())
			{
				int32_t iTotalBoneIndex = -1;
				for (int32_t k = 0; k < (int32_t)bones.size(); ++k)
				{
					if (strcmp(bones[k].szName, pAIMesh->mName.C_Str()) == 0)
					{
						iTotalBoneIndex = k;
						break;
					}
				}
				if (iTotalBoneIndex >= 0)
				{
					XMFLOAT4X4 identity{};
					XMStoreFloat4x4(&identity, XMMatrixIdentity());
					meshBones.push_back({ iTotalBoneIndex, identity });
				}
			}
		}

		MESH_HEADER meshHeader{};
		strcpy_s(meshHeader.szName, pAIMesh->mName.C_Str());
		meshHeader.iNumVertices   = pAIMesh->mNumVertices;
		meshHeader.iNumIndices    = pAIMesh->mNumFaces * 3;
		meshHeader.iMaterialIndex = pAIMesh->mMaterialIndex;
		meshHeader.iNumBones      = (uint32_t)meshBones.size();
		file.write(reinterpret_cast<const char*>(&meshHeader), sizeof(MESH_HEADER));

		for (const auto& mb : meshBones)
		{
			file.write(reinterpret_cast<const char*>(&mb.iTotalBoneIndex), sizeof(int32_t));
			file.write(reinterpret_cast<const char*>(&mb.OffsetMatrix),    sizeof(XMFLOAT4X4));
		}

		if (MODEL::ANIM == eType)
		{
			std::vector<VTXANIMMESH> vertices(pAIMesh->mNumVertices);

			for (uint32_t v = 0; v < pAIMesh->mNumVertices; ++v)
			{
				memcpy(&vertices[v].vPosition, &pAIMesh->mVertices[v], sizeof(XMFLOAT3));
				memcpy(&vertices[v].vNormal,   &pAIMesh->mNormals[v],  sizeof(XMFLOAT3));
				if (pAIMesh->mTangents)
				{
					memcpy(&vertices[v].vTangent,  &pAIMesh->mTangents[v],   sizeof(XMFLOAT3));
					memcpy(&vertices[v].vBinormal, &pAIMesh->mBitangents[v], sizeof(XMFLOAT3));
				}
				if (pAIMesh->mTextureCoords[0])
					memcpy(&vertices[v].vTexcoord, &pAIMesh->mTextureCoords[0][v], sizeof(XMFLOAT2));
			}

			uint32_t iBadVId = 0;
			for (uint32_t b = 0; b < pAIMesh->mNumBones; ++b)
			{
				const aiBone* pAIBone = pAIMesh->mBones[b];
				for (uint32_t w = 0; w < pAIBone->mNumWeights; ++w)
				{
					uint32_t vId = pAIBone->mWeights[w].mVertexId;
					float    wt  = pAIBone->mWeights[w].mWeight;

					if (vId >= pAIMesh->mNumVertices)
					{
						++iBadVId;
						continue;
					}

					if      (0.f == vertices[vId].vBlendWeights.x) { vertices[vId].vBlendIndices.x = b; vertices[vId].vBlendWeights.x = wt; }
					else if (0.f == vertices[vId].vBlendWeights.y) { vertices[vId].vBlendIndices.y = b; vertices[vId].vBlendWeights.y = wt; }
					else if (0.f == vertices[vId].vBlendWeights.z) { vertices[vId].vBlendIndices.z = b; vertices[vId].vBlendWeights.z = wt; }
					else if (0.f == vertices[vId].vBlendWeights.w) { vertices[vId].vBlendIndices.w = b; vertices[vId].vBlendWeights.w = wt; }
				}
			}
			if (iBadVId > 0)
				std::cout << "[Converter] Mesh " << i << " (" << pAIMesh->mName.C_Str()
					<< "): skipped " << iBadVId << " bone weights with out-of-range vertex id" << std::endl;

			file.write(reinterpret_cast<const char*>(vertices.data()), sizeof(VTXANIMMESH) * pAIMesh->mNumVertices);
		}
		else if (MODEL::MAP == eType)
		{
			// assimp가 FBX UV 레이어 이름을 안 넘겨주므로 순서 규칙으로 판정.
			// soulstruct 익스포트 순서: UVTexture0, UVLightmap, (UVData_Wind 등...), UVTexture1(항상 마지막).
			// 예외는 m5001(마지막이 WindB)뿐인데 Multi 머티리얼이 없어 세트2 UV 미사용 — B1A18 43개 전수 확인(2026-07-18).
			const uint32_t iNumUV  = pAIMesh->GetNumUVChannels();
			const int32_t iBaseUV  = 0;
			const int32_t iLightUV = 1;
			const int32_t iSet2UV  = (iNumUV >= 3) ? static_cast<int32_t>(iNumUV) - 1 : iBaseUV;

			for (uint32_t v = 0; v < pAIMesh->mNumVertices; ++v)
			{
				VTXMAPMESH vtx{};
				memcpy(&vtx.vPosition, &pAIMesh->mVertices[v], sizeof(XMFLOAT3));
				memcpy(&vtx.vNormal,   &pAIMesh->mNormals[v],  sizeof(XMFLOAT3));
				if (pAIMesh->mTangents)
				{
					memcpy(&vtx.vTangent,  &pAIMesh->mTangents[v],   sizeof(XMFLOAT3));
					memcpy(&vtx.vBinormal, &pAIMesh->mBitangents[v], sizeof(XMFLOAT3));
				}
				if (pAIMesh->mTextureCoords[iBaseUV])
					memcpy(&vtx.vTexcoord, &pAIMesh->mTextureCoords[iBaseUV][v], sizeof(XMFLOAT2));
				if (pAIMesh->mTextureCoords[iLightUV])
					memcpy(&vtx.vTexcoord2, &pAIMesh->mTextureCoords[iLightUV][v], sizeof(XMFLOAT2));
				if (pAIMesh->mTextureCoords[iSet2UV])
					memcpy(&vtx.vTexcoord3, &pAIMesh->mTextureCoords[iSet2UV][v], sizeof(XMFLOAT2));
				if (pAIMesh->mColors[0])
					memcpy(&vtx.vColor, &pAIMesh->mColors[0][v], sizeof(XMFLOAT4));
				file.write(reinterpret_cast<const char*>(&vtx), sizeof(VTXMAPMESH));
			}
		}
		else
		{
			for (uint32_t v = 0; v < pAIMesh->mNumVertices; ++v)
			{
				VTXMESH vtx{};
				memcpy(&vtx.vPosition, &pAIMesh->mVertices[v], sizeof(XMFLOAT3));
				memcpy(&vtx.vNormal,   &pAIMesh->mNormals[v],  sizeof(XMFLOAT3));
				if (pAIMesh->mTangents)
				{
					memcpy(&vtx.vTangent,  &pAIMesh->mTangents[v],   sizeof(XMFLOAT3));
					memcpy(&vtx.vBinormal, &pAIMesh->mBitangents[v], sizeof(XMFLOAT3));
				}
				if (pAIMesh->mTextureCoords[0])
					memcpy(&vtx.vTexcoord, &pAIMesh->mTextureCoords[0][v], sizeof(XMFLOAT2));
				file.write(reinterpret_cast<const char*>(&vtx), sizeof(VTXMESH));
			}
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

bool CModelConverter::Ready_Materials(std::ofstream& file, const char* pFBXPath, MODEL eType)
{
	char szDrive[MAX_PATH]{}, szDir[MAX_PATH]{}, szFName[MAX_PATH]{};
	_splitpath_s(pFBXPath, szDrive, MAX_PATH, szDir, MAX_PATH, szFName, MAX_PATH, nullptr, 0);
	char szMTDPath[MAX_PATH]{};
	sprintf_s(szMTDPath, "%s%s%s.mtd", szDrive, szDir, szFName);

	static const char* slotKeys[NUM_TOTAL_TEXTURE_TYPES] = { "diffuse", "normal", "specular", "lightmap", "diffuse2", "normal2", "specular2" };

	map<uint32_t, array<string, NUM_TOTAL_TEXTURE_TYPES>> mtdMap;

	ifstream mtdFile(szMTDPath);
	if (mtdFile.is_open())
	{
		json j = json::parse(mtdFile, nullptr, false);
		if (!j.is_discarded())
		{
			for (auto& [key, val] : j.items())
			{
				uint32_t idx = static_cast<uint32_t>(stoul(key));
				for (uint32_t s = 0; s < NUM_TOTAL_TEXTURE_TYPES; ++s)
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

		// MAP 전용: 두 번째 텍스처 세트(diffuse2/normal2/specular2) 경로를 이어서 기록
		if (MODEL::MAP == eType)
		{
			for (uint32_t s = NUM_TEXTURE_TYPES; s < NUM_TOTAL_TEXTURE_TYPES; ++s)
			{
				char szExtraPath[MAX_PATH]{};
				if (it != mtdMap.end())
					strcpy_s(szExtraPath, it->second[s].c_str());
				file.write(szExtraPath, MAX_PATH);
			}
		}
	}

	return true;
}

void CModelConverter::GatherNodes(const aiNode* pNode, int32_t iParentIndex, std::vector<BONE_HEADER>& bones)
{
	BONE_HEADER bone{};
	strcpy_s(bone.szName, pNode->mName.C_Str());
	bone.iParentBoneIndex = iParentIndex;

	aiMatrix4x4 t = pNode->mTransformation;
	t.Transpose();
	memcpy(&bone.TransformationMatrix, &t, sizeof(XMFLOAT4X4));

	int32_t myIndex = static_cast<int32_t>(bones.size());
	bones.push_back(bone);

	for (uint32_t i = 0; i < pNode->mNumChildren; ++i)
		GatherNodes(pNode->mChildren[i], myIndex, bones);
}

bool CModelConverter::Upgrade(const char* pOldBin, const char* pNewBin)
{
	struct OLD_MODEL_HEADER { uint32_t iNumMeshes; uint32_t iNumMaterials; uint32_t eType; };
	struct OLD_MESH_HEADER  { uint32_t iNumVertices; uint32_t iNumIndices; uint32_t iMaterialIndex; };

	ifstream src(pOldBin, ios::binary);
	if (!src.is_open())
		return false;

	uint8_t peek[20]{};
	if (!src.read(reinterpret_cast<char*>(peek), sizeof(peek)))
		return false;
	src.seekg(0, ios::beg);

	uint32_t numMeshes = *reinterpret_cast<uint32_t*>(peek + 0);
	uint32_t field8    = *reinterpret_cast<uint32_t*>(peek + 8);
	uint32_t field12   = *reinterpret_cast<uint32_t*>(peek + 12);

	if (numMeshes == 0 || numMeshes > 5000 || field8 > 1 || field12 < 3)
		return false;

	OLD_MODEL_HEADER oldModel{};
	src.read(reinterpret_cast<char*>(&oldModel), sizeof(OLD_MODEL_HEADER));

	ofstream dst(pNewBin, ios::binary);
	if (!dst.is_open())
		return false;

	MODEL_HEADER newModel{};
	newModel.iNumMeshes     = oldModel.iNumMeshes;
	newModel.iNumMaterials  = oldModel.iNumMaterials;
	newModel.iNumBones      = 0;
	newModel.iNumAnimations = 0;
	newModel.eType          = static_cast<MODEL>(oldModel.eType);
	dst.write(reinterpret_cast<const char*>(&newModel), sizeof(MODEL_HEADER));

	constexpr uint32_t VTXMESH_SIZE    = 56;
	constexpr uint32_t MAT_HEADER_SIZE = 4 * MAX_PATH;

	for (uint32_t i = 0; i < oldModel.iNumMeshes; ++i)
	{
		OLD_MESH_HEADER oldMesh{};
		src.read(reinterpret_cast<char*>(&oldMesh), sizeof(OLD_MESH_HEADER));

		MESH_HEADER newMesh{};
		newMesh.iNumVertices   = oldMesh.iNumVertices;
		newMesh.iNumIndices    = oldMesh.iNumIndices;
		newMesh.iMaterialIndex = oldMesh.iMaterialIndex;
		newMesh.iNumBones      = 0;
		dst.write(reinterpret_cast<const char*>(&newMesh), sizeof(MESH_HEADER));

		uint32_t iVtxBytes = oldMesh.iNumVertices * VTXMESH_SIZE;
		std::vector<char> vtxBuf(iVtxBytes);
		src.read(vtxBuf.data(), iVtxBytes);
		dst.write(vtxBuf.data(), iVtxBytes);

		uint32_t iIdxBytes = oldMesh.iNumIndices * sizeof(uint32_t);
		std::vector<char> idxBuf(iIdxBytes);
		src.read(idxBuf.data(), iIdxBytes);
		dst.write(idxBuf.data(), iIdxBytes);
	}

	for (uint32_t i = 0; i < oldModel.iNumMaterials; ++i)
	{
		std::vector<char> matBuf(MAT_HEADER_SIZE);
		src.read(matBuf.data(), MAT_HEADER_SIZE);
		dst.write(matBuf.data(), MAT_HEADER_SIZE);
	}

	std::cout << "[Upgrade] " << pOldBin
		<< "  meshes=" << oldModel.iNumMeshes
		<< "  mats=" << oldModel.iNumMaterials << std::endl;
	return true;
}

/* ------------------------------------------------------------------ */
/*  Navigation (Navmesh)                                              */
/* ------------------------------------------------------------------ */

// 머티리얼 이름("Navmesh Flag Wall" 등)에서 플래그 추출. 더 구체적인 이름을 먼저 검사해야
// 부분 문자열 충돌(FloorBeneathWall⊃Wall, BlockExit⊃Exit)을 피할 수 있음.
static CELLFLAG Parse_CellFlag(const std::string& strMaterialName)
{
	static const std::pair<const char*, CELLFLAG> table[] = {
		{ "FloorBeneathWall", CELLFLAG::FLOOR_BENEATH_WALL },
		{ "BlockExit",        CELLFLAG::BLOCK_EXIT },
		{ "Default",          CELLFLAG::DEFAULT },
		{ "Exit",             CELLFLAG::EXIT },
		{ "Wall",             CELLFLAG::WALL },
		{ "Door",             CELLFLAG::DOOR },
		{ "Ladder",           CELLFLAG::LADDER },
		{ "Degenerate",       CELLFLAG::DEGENERATE },
		{ "LargeSpace",       CELLFLAG::LARGE_SPACE },
	};

	for (const auto& [name, flag] : table)
	{
		if (strMaterialName.find(name) != std::string::npos)
			return flag;
	}

	return CELLFLAG::DEFAULT;
}

bool CModelConverter::Convert_Navigation(const char* pFBXPath, const char* pOutPath)
{
	Assimp::Importer importer;
	const aiScene* pScene = importer.ReadFile(pFBXPath, aiProcess_ConvertToLeftHanded | aiProcess_PreTransformVertices);

	if (!pScene)
	{
		std::cerr << "[Converter] Failed to load FBX: " << pFBXPath << std::endl;
		return false;
	}

	std::vector<NAV_CELL> cells;

	for (uint32_t i = 0; i < pScene->mNumMeshes; ++i)
	{
		const aiMesh* pAIMesh = pScene->mMeshes[i];

		aiString aiMatName;
		pScene->mMaterials[pAIMesh->mMaterialIndex]->Get(AI_MATKEY_NAME, aiMatName);
		CELLFLAG eFlag = Parse_CellFlag(aiMatName.C_Str());

		for (uint32_t f = 0; f < pAIMesh->mNumFaces; ++f)
		{
			const aiFace& face = pAIMesh->mFaces[f];
			if (face.mNumIndices != 3)
				continue;

			NAV_CELL cell{};
			memcpy(&cell.vPointA, &pAIMesh->mVertices[face.mIndices[0]], sizeof(XMFLOAT3));
			memcpy(&cell.vPointB, &pAIMesh->mVertices[face.mIndices[1]], sizeof(XMFLOAT3));
			memcpy(&cell.vPointC, &pAIMesh->mVertices[face.mIndices[2]], sizeof(XMFLOAT3));
			cell.iFlag = static_cast<uint32_t>(eFlag);

			cells.push_back(cell);
		}
	}

	std::ofstream file(pOutPath, std::ios::binary);
	if (!file.is_open())
	{
		std::cerr << "[Converter] Failed to open output file: " << pOutPath << std::endl;
		return false;
	}

	uint32_t iNumCells = static_cast<uint32_t>(cells.size());
	file.write(reinterpret_cast<const char*>(&iNumCells), sizeof(uint32_t));
	file.write(reinterpret_cast<const char*>(cells.data()), sizeof(NAV_CELL) * iNumCells);

	std::cout << "[Converter] Navigation Done: " << pOutPath << std::endl;
	std::cout << "  Cells : " << iNumCells << std::endl;

	return true;
}

bool CModelConverter::Convert_Collision(const char* pFBXPath, const char* pOutPath)
{
	Assimp::Importer importer;
	const aiScene* pScene = importer.ReadFile(pFBXPath, aiProcess_ConvertToLeftHanded | aiProcess_PreTransformVertices);

	if (!pScene)
	{
		std::cerr << "[Converter] Failed to load FBX: " << pFBXPath << std::endl;
		return false;
	}

	std::vector<COLLISION_TRIANGLE> triangles;
	uint32_t iSkippedMeshes = 0;

	for (uint32_t i = 0; i < pScene->mNumMeshes; ++i)
	{
		const aiMesh* pAIMesh = pScene->mMeshes[i];

		aiString aiMatName;
		pScene->mMaterials[pAIMesh->mMaterialIndex]->Get(AI_MATKEY_NAME, aiMatName);

		// Hi = 플레이어 물리 전용 정밀 콜리전, Lo = AI용 단순화 콜리전. Lo는 비주얼보다 높아서 제외.
		if (std::string(aiMatName.C_Str()).find("(Lo)") != std::string::npos)
		{
			++iSkippedMeshes;
			continue;
		}

		for (uint32_t f = 0; f < pAIMesh->mNumFaces; ++f)
		{
			const aiFace& face = pAIMesh->mFaces[f];
			if (face.mNumIndices != 3)
				continue;

			COLLISION_TRIANGLE tri{};
			memcpy(&tri.vPointA, &pAIMesh->mVertices[face.mIndices[0]], sizeof(XMFLOAT3));
			memcpy(&tri.vPointB, &pAIMesh->mVertices[face.mIndices[1]], sizeof(XMFLOAT3));
			memcpy(&tri.vPointC, &pAIMesh->mVertices[face.mIndices[2]], sizeof(XMFLOAT3));
			strcpy_s(tri.szMaterial, aiMatName.C_Str());

			triangles.push_back(tri);
		}
	}

	std::ofstream file(pOutPath, std::ios::binary);
	if (!file.is_open())
	{
		std::cerr << "[Converter] Failed to open output file: " << pOutPath << std::endl;
		return false;
	}

	uint32_t iNumTriangles = static_cast<uint32_t>(triangles.size());
	file.write(reinterpret_cast<const char*>(&iNumTriangles), sizeof(uint32_t));
	file.write(reinterpret_cast<const char*>(triangles.data()), sizeof(COLLISION_TRIANGLE) * iNumTriangles);

	std::cout << "[Converter] Collision Done: " << pOutPath << std::endl;
	std::cout << "  Triangles : " << iNumTriangles << std::endl;
	std::cout << "  Skipped Hi-res meshes : " << iSkippedMeshes << " / " << pScene->mNumMeshes << std::endl;

	return true;
}

}
