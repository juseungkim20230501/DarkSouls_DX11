#ifndef Engine_Struct_h__
#define Engine_Struct_h__

#include "Engine_Typedef.h"

namespace Engine
{
	typedef struct tagEngineDesc
	{
		HINSTANCE hInst = {};
		HWND hWnd = {};
		WINMODE eWinMode = { WINMODE::END };
		uint32_t iNumLevels = {};
		uint32_t iWinSizeX{}, iWinSizeY{};
	} ENGINE_DESC;

	typedef struct tagLightDesc
	{
		LIGHT eType;
		XMFLOAT4 vDirection;

		XMFLOAT4 vDiffuse, vAmbient, vSpecular;
	} LIGHT_DESC;

	typedef struct tagVertexPositionTexCoord
	{
		XMFLOAT3 vPosition;
		XMFLOAT2 vTexcoord;

		static constexpr uint32_t iNumElements = { 2 };
		static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	} VTXTEX;

	typedef struct tagVertexPositionNormalTexCoord
	{
		XMFLOAT3 vPosition;
		XMFLOAT3 vNormal;
		XMFLOAT2 vTexcoord;

		static constexpr uint32_t iNumElements = { 3 };
		static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	} VTXNORTEX;

	typedef struct tagVertexMesh
	{
		XMFLOAT3 vPosition;
		XMFLOAT3 vNormal;
		XMFLOAT3 vTangent;
		XMFLOAT3 vBinormal;
		XMFLOAT2 vTexcoord;

		static constexpr uint32_t iNumElements = { 5 };
		static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 48, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	} VTXMESH;










	/* For. Binary I/O */

	typedef struct tagModelHeader
	{
		uint32_t iNumMeshes;
		uint32_t iNumMaterials;
		MODEL eType;
	} MODEL_HEADER;

	typedef struct tagMeshHeader
	{
		uint32_t iNumVertices;
		uint32_t iNumIndices;
		uint32_t iMaterialIndex;
	} MESH_HEADER;

	typedef struct tagMaterialHeader
	{
		char szTexturePaths[ETOUI(TEXTURE::END)][MAX_PATH];
	} MATERIAL_HEADER;
}

#endif // Engine_Struct_h__
