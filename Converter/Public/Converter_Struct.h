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

	typedef struct tagVertexAnimationMesh
	{
		XMFLOAT3 vPosition;
		XMFLOAT3 vNormal;
		XMFLOAT3 vTangent;
		XMFLOAT3 vBinormal;
		XMFLOAT2 vTexcoord;
		XMUINT4  vBlendIndices;
		XMFLOAT4 vBlendWeights;
	} VTXANIMMESH;

	// 맵 전용: UV2(라이트맵) + UV3(두 번째 텍스처 세트) + 정점 컬러(알파 = Multi 블렌드 가중치) 포함
	typedef struct tagVertexMapMesh
	{
		XMFLOAT3 vPosition;
		XMFLOAT3 vNormal;
		XMFLOAT3 vTangent;
		XMFLOAT3 vBinormal;
		XMFLOAT2 vTexcoord;
		XMFLOAT2 vTexcoord2;
		XMFLOAT2 vTexcoord3;
		XMFLOAT4 vColor;
	} VTXMAPMESH;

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

	// TEXTURE enum 순서: DIFFUSE=0, NORMAL=1, SPECULAR=2, EMISSIVE(lightmap)=3
	static constexpr uint32_t NUM_TEXTURE_TYPES = 4;

	// MAP 전용 추가 슬롯: DIFFUSE2=4, NORMAL2=5, SPECULAR2=6.
	// MATERIAL_HEADER 뒤에 이어서 기록되며, 비-MAP 모델의 bin 포맷은 그대로 유지됨.
	static constexpr uint32_t NUM_MAP_EXTRA_TEXTURES = 3;
	static constexpr uint32_t NUM_TOTAL_TEXTURE_TYPES = NUM_TEXTURE_TYPES + NUM_MAP_EXTRA_TEXTURES;

	typedef struct tagMaterialHeader
	{
		char szTexturePaths[NUM_TEXTURE_TYPES][MAX_PATH];
	} MATERIAL_HEADER;

	typedef struct tagBoneHeader
	{
		char       szName[MAX_PATH];
		int32_t    iParentBoneIndex;
		XMFLOAT4X4 TransformationMatrix;
	} BONE_HEADER;

	typedef struct tagKeyFrame
	{
		float    fTrackPosition;
		XMFLOAT3 vScale;
		XMFLOAT4 vRotation;
		XMFLOAT3 vTranslation;
	} KEYFRAME;

	typedef struct tagChannelHeader
	{
		char     szName[MAX_PATH];
		uint32_t iNumKeyFrames;
	} CHANNEL_HEADER;

	typedef struct tagAnimationHeader
	{
		char     szName[MAX_PATH];
		float    fDuration;
		float    fTickPerSecond;
		uint32_t iNumChannels;
	} ANIMATION_HEADER;

	typedef struct tagNavCell
	{
		XMFLOAT3 vPointA;
		XMFLOAT3 vPointB;
		XMFLOAT3 vPointC;
		uint32_t iFlag;
	} NAV_CELL;

	typedef struct tagCollisionTriangle
	{
		XMFLOAT3 vPointA;
		XMFLOAT3 vPointB;
		XMFLOAT3 vPointC;
		char     szMaterial[MAX_PATH];
	} COLLISION_TRIANGLE;
}