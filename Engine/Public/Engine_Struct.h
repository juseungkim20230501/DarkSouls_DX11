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
		XMFLOAT4 vPosition;
		float fRange;
		XMFLOAT4 vDiffuse, vAmbient, vSpecular;
	} LIGHT_DESC;

	typedef struct tagVertexPosition
	{
		XMFLOAT3 vPosition;

		static constexpr uint32_t		iNumElements = { 1 };
		static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	} VTXPOS;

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

	typedef struct tagVertexAnimationMesh
	{
		XMFLOAT3			vPosition;
		XMFLOAT3			vNormal;
		XMFLOAT3			vTangent;
		XMFLOAT3			vBinormal;
		XMFLOAT2			vTexcoord;
		XMUINT4				vBlendIndices;
		XMFLOAT4			vBlendWeights;

		static constexpr uint32_t		iNumElements = { 7 };
		static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 48, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BLENDINDEX", 0, DXGI_FORMAT_R32G32B32A32_UINT, 0, 56, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BLENDWEIGHT", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 72, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	}VTXANIMMESH;

	/* 맵 전용: UV2(라이트맵) + UV3(두 번째 텍스처 세트) + 정점 컬러(알파 = Multi 블렌드 가중치) 포함 */
	typedef struct tagVertexMapMesh
	{
		XMFLOAT3			vPosition;
		XMFLOAT3			vNormal;
		XMFLOAT3			vTangent;
		XMFLOAT3			vBinormal;
		XMFLOAT2			vTexcoord;
		XMFLOAT2			vTexcoord2;
		XMFLOAT2			vTexcoord3;
		XMFLOAT4			vColor;

		static constexpr uint32_t		iNumElements = { 8 };
		static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 48, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 1, DXGI_FORMAT_R32G32_FLOAT, 0, 56, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 2, DXGI_FORMAT_R32G32_FLOAT, 0, 64, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 72, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	}VTXMAPMESH;

	typedef struct tagVertexInstanceParticle
	{
		XMFLOAT4 vRight;
		XMFLOAT4 vUp;
		XMFLOAT4 vLook;
		XMFLOAT4 vTranslation;
		XMFLOAT2 vLifeTime;

		static constexpr uint32_t		iNumElements = { 6 };
		static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "WORLD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
			{ "WORLD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
			{ "WORLD", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
			{ "WORLD", 3, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 48, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 1, 64, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		};
	}VTXINSTANCE_PARTICLE;
	





	/* For. Binary I/O */

	typedef struct tagModelHeader
	{
		uint32_t iNumMeshes;
		uint32_t iNumMaterials;
		uint32_t iNumBones;
		uint32_t iNumAnimations;
		MODEL    eType;
	} MODEL_HEADER;

	typedef struct tagMeshHeader
	{
		char     szName[MAX_PATH];
		uint32_t iNumVertices;
		uint32_t iNumIndices;
		uint32_t iMaterialIndex;
		uint32_t iNumBones;
	} MESH_HEADER;

	/* bin에 기록되는 기본 슬롯 4개(DIFFUSE/NORMAL/SPECULAR/LIGHTMAP).
	   MAP 모델은 이 뒤에 DIFFUSE2/NORMAL2/SPECULAR2 경로 3개가 이어서 기록됨. */
	static constexpr uint32_t NUM_BASE_TEXTURE_TYPES = 4;

	typedef struct tagMaterialHeader
	{
		char szTexturePaths[NUM_BASE_TEXTURE_TYPES][MAX_PATH];
	} MATERIAL_HEADER;

	typedef struct tagBoneHeader
	{
		char szName[MAX_PATH];
		int32_t  iParentBoneIndex;
		float4x4_t TransformationMatrix;
	} BONE_HEADER;

	typedef struct tagKeyFrame
	{
		float fTrackPosition;
		float3_t vScale;
		float4_t vRotation;
		float3_t vTranslation;
	} KEYFRAME;

	typedef struct tagChannelHeader
	{
		char szName[MAX_PATH];
		uint32_t iNumKeyFrames;
	} CHANNEL_HEADER;

	typedef struct tagAnimationHeader
	{
		char szName[MAX_PATH];
		float fDuration;
		float fTickPerSecond;
		uint32_t iNumChannels;
	} ANIMATION_HEADER;

	typedef struct tagNavCell
	{
		float3_t vPointA;
		float3_t vPointB;
		float3_t vPointC;
		uint32_t iFlag;
	} NAV_CELL;

	typedef struct tagCollisionTriangle
	{
		float3_t vPointA;
		float3_t vPointB;
		float3_t vPointC;
		char     szMaterial[MAX_PATH];
	} COLLISION_TRIANGLE;
}

#endif // Engine_Struct_h__
