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

	// 맵 전용: UV2(라이트맵 좌표) 포함
	typedef struct tagVertexMapMesh
	{
		XMFLOAT3 vPosition;
		XMFLOAT3 vNormal;
		XMFLOAT3 vTangent;
		XMFLOAT3 vBinormal;
		XMFLOAT2 vTexcoord;
		XMFLOAT2 vTexcoord2;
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