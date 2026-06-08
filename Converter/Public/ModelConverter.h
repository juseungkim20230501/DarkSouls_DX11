#pragma once

#include "Converter_Defines.h"

namespace Converter
{

class CModelConverter
{
public:
	// pFBXPath  : FBX 파일 경로
	// pOutPath  : 출력 .bin 파일 경로
	// eType     : NONANIM이면 노드 계층을 정점에 굽고, ANIM이면 보존
	bool Convert(const char* pFBXPath, const char* pOutPath, MODEL eType);

private:
	bool Ready_Meshes(std::ofstream& file);
	bool Ready_Materials(std::ofstream& file, const char* pFBXPath);

private:
	const aiScene* m_pAIScene = { nullptr };
	Assimp::Importer m_Importer = {};
};

}