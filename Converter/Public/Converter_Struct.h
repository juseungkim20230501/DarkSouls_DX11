#pragma once

namespace Converter
{
	typedef struct tagVertexMesh
	{
		XMFLOAT3 vPosition;
		XMFLOAT3 vNormal;
		XMFLOAT3 vTangent;
		XMFLOAT3 vBinormal;
		XMFLOAT2 vTexcoord;
	} VTXMESH;

	typedef struct tagModelHeader
	{
		uint32_t iNumMeshes;
		uint32_t iNumMaterials;
		MODEL    eType;
	} MODEL_HEADER;

	typedef struct tagMeshHeader
	{
		uint32_t iNumVertices;
		uint32_t iNumIndices;
		uint32_t iMaterialIndex;
	} MESH_HEADER;

	// TEXTURE enum 순서: DIFFUSE=0, NORMAL=1, SPECULAR=2, EMISSIVE(lightmap)=3
	static constexpr uint32_t NUM_TEXTURE_TYPES = 4;

	typedef struct tagMaterialHeader
	{
		char szTexturePaths[NUM_TEXTURE_TYPES][MAX_PATH];
	} MATERIAL_HEADER;
}