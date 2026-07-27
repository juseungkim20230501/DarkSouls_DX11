#pragma once

#include "Converter_Defines.h"

namespace Converter
{

class CModelConverter
{
public:
	// pAnimFolderPath: ANIM 타입일 때 추가 애니메이션 FBX 폴더 경로 (nullptr 가능)
	bool Convert(const char* pFBXPath, const char* pOutPath, MODEL eType, const char* pAnimFolderPath = nullptr);

	// 구버전 .bin → 현재 포맷으로 업그레이드. FBX 불필요.
	bool Upgrade(const char* pOldBin, const char* pNewBin);

	// Navmesh FBX(Soulstruct Blender Plugin Export) → Cell(Point+Flag) 바이너리
	bool Convert_Navigation(const char* pFBXPath, const char* pOutPath);

	// Collision FBX(Soulstruct Blender Plugin Export, Havok HKX) → Triangle(Point+Material) 바이너리
	bool Convert_Collision(const char* pFBXPath, const char* pOutPath);

private:
	bool Ready_Meshes(std::ofstream& file, MODEL eType, const std::vector<BONE_HEADER>& bones);
	bool Ready_Materials(std::ofstream& file, const char* pFBXPath, MODEL eType);

	void GatherNodes(const aiNode* pNode, int32_t iParentIndex, std::vector<BONE_HEADER>& bones);

private:
	const aiScene*    m_pAIScene = { nullptr };
	Assimp::Importer  m_Importer = {};
};

}
