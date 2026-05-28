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

	typedef struct tagMeshHeader
	{
		uint32_t iNumVertices;
		uint32_t iNumIndices;
	} MESH_HEADER;

	typedef struct tagModelHeader
	{
		uint32_t iNumMeshes;
		MODEL    eType;
	} MODEL_HEADER;
}