#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CModel final : public CComponent
{
private:
	CModel(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	CModel(const CModel& Prototype);
public:
	virtual ~CModel();

public:
	uint32_t Get_NumMeshes() const { return m_iNumMeshes; }
	matrix_t Get_BoneMatrix(const char_t* pBoneName);

	void Set_Animation(uint32_t iAnimIndex, bool_t isLoop = false);

	uint32_t      Get_NumAnimations() const { return m_iNumAnimations; }
	uint32_t      Get_CurrentAnimIndex() const { return m_iCurrentAnimIndex; }
	const char_t* Get_AnimationName(uint32_t iAnimIndex) const;
	f32_t         Get_CurrentAnimProgress() const;

	void Set_RootMotionBone(const char_t* pBoneName);
	void Clear_RootBoneRotation();
	void Skip_Blend() { m_isBlending = false; }

public:
	virtual HRESULT Initialize_Prototype(const char_t* pModelFilePath, fmatrix_t PreTransformMatrix);
	virtual HRESULT Initialize(void* pArg) override;

public:
	HRESULT Render(uint32_t iMeshIndex);
	bool_t  Play_Animation(f32_t fTimeDelta, vector_t* pRootMotionDelta = nullptr, vector_t* pRootMotionRotationDelta = nullptr);
	HRESULT Bind_BoneMatrices(shared_ptr<class CShader> pShader, const char_t* pConstantName, uint32_t iMeshIndex);
	HRESULT Bind_Material(shared_ptr<class CShader> pShader, const char_t* pConstantName, uint32_t iMeshIndex, TEXTURE eType, uint32_t iTextureIndex = 0);
	const string& Get_MaterialTexturePath(uint32_t iMeshIndex, TEXTURE eType) const;

private:
	MODEL      m_eType           = { MODEL::END };
	uint32_t   m_iNumMeshes      = {};
	vector<shared_ptr<class CMesh>>     m_Meshes;
	float4x4_t m_PreTransformMatrix = {};

	uint32_t   m_iNumMaterials   = {};
	vector<shared_ptr<class CMaterial>> m_Materials;

	uint32_t   m_iNumBones       = {};
	vector<shared_ptr<class CBone>>     m_Bones;

	uint32_t   m_iCurrentAnimIndex = {};
	uint32_t   m_iNumAnimations    = {};
	vector<shared_ptr<class CAnimation>> m_Animations;
	bool_t     m_isAnimLoop        = { false };
	uint32_t   m_iRootBoneIndex    = { 0 };
	float4_t   m_vPrevRootTranslation = {};
	float4_t   m_vPrevRootRotation    = { 0.f, 0.f, 0.f, 1.f };
	float4_t   m_vClipBaseRotation    = { 0.f, 0.f, 0.f, 1.f };	/* 현재 클립 0프레임의 루트본 회전(리그 바인드 오프셋 포함) — 스키닝에는 매 프레임 이 값으로 고정해서 자식 본 체인이 안 틀어지게 함 */


	bool_t     m_isBlending        = { false };
	f32_t      m_fBlendElapsed     = {};
	f32_t      m_fBlendDuration    = { 0.2f };
	vector<float4x4_t> m_BlendFromMatrices;

private:
	HRESULT Ready_Bones(ifstream& file);
	HRESULT Ready_Meshes(ifstream& file);
	HRESULT Ready_Materials(ifstream& file, const char_t* pModelFilePath);
	HRESULT Ready_Animations(ifstream& file);

public:
	static unique_ptr<CModel> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
