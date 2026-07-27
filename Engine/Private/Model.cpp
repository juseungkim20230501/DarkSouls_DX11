#include "Model.h"

#include "Bone.h"
#include "Mesh.h"
#include "Material.h"
#include "Animation.h"

CModel::CModel(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CComponent { pDevice, pContext }
{
}

CModel::CModel(const CModel& Prototype)
	: CComponent             { Prototype }
	, m_eType                { Prototype.m_eType }
	, m_iNumMeshes           { Prototype.m_iNumMeshes }
	, m_Meshes               { Prototype.m_Meshes }
	, m_PreTransformMatrix   { Prototype.m_PreTransformMatrix }
	, m_iNumMaterials        { Prototype.m_iNumMaterials }
	, m_Materials            { Prototype.m_Materials }
	, m_iNumBones            { Prototype.m_iNumBones }
	, m_iNumAnimations       { Prototype.m_iNumAnimations }
	, m_iCurrentAnimIndex    { Prototype.m_iCurrentAnimIndex }
	, m_isAnimLoop           { Prototype.m_isAnimLoop }
	, m_iRootBoneIndex       { Prototype.m_iRootBoneIndex }
{
	for (auto& pBone : Prototype.m_Bones)
		m_Bones.push_back(pBone->Clone());

	for (auto& pAnim : Prototype.m_Animations)
		m_Animations.push_back(pAnim->Clone());
}

CModel::~CModel()
{
}

HRESULT CModel::Initialize_Prototype(const char_t* pModelFilePath, fmatrix_t PreTransformMatrix)
{
	ifstream file(pModelFilePath, ios::binary);
	if (!file.is_open())
		return E_FAIL;

	MODEL_HEADER ModelHeader{};
	file.read(reinterpret_cast<char*>(&ModelHeader), sizeof(MODEL_HEADER));

	m_iNumMeshes      = ModelHeader.iNumMeshes;
	m_iNumMaterials   = ModelHeader.iNumMaterials;
	m_iNumBones       = ModelHeader.iNumBones;
	m_iNumAnimations  = ModelHeader.iNumAnimations;
	m_eType           = ModelHeader.eType;

	XMStoreFloat4x4(&m_PreTransformMatrix, PreTransformMatrix);

	if (FAILED(Ready_Bones(file)))
		return E_FAIL;

	if (FAILED(Ready_Meshes(file)))
		return E_FAIL;

	if (FAILED(Ready_Materials(file, pModelFilePath)))
		return E_FAIL;

	if (FAILED(Ready_Animations(file)))
		return E_FAIL;

	for (auto& pBone : m_Bones)
		pBone->Update_CombinedTransformationMatrix(m_Bones, PreTransformMatrix);

	return S_OK;
}

HRESULT CModel::Initialize(void* pArg)
{
	return S_OK;
}

void CModel::Set_Animation(uint32_t iAnimIndex, bool_t isLoop)
{
	if (iAnimIndex >= m_iNumAnimations)
		return;

	if (m_iCurrentAnimIndex != iAnimIndex)
	{
		m_BlendFromMatrices.clear();

		for (auto& pBone : m_Bones)
		{
			float4x4_t Matrix{};
			XMStoreFloat4x4(&Matrix, pBone->Get_TransformationMatrix());
			m_BlendFromMatrices.push_back(Matrix);
		}

		m_isBlending    = true;
		m_fBlendElapsed = 0.f;

		m_Animations[iAnimIndex]->Reset();

		/* 새 애니메이션 0프레임의 루트본 회전/이동을 기준값으로 미리 캐시 — 리그마다 바인드 회전/위치가 identity/원점이 아닐 수 있어서
		   그냥 identity/0으로 리셋하면 전환 즉시 그 바인드 오프셋만큼 허상 델타가 생김 (회전은 이미 이렇게 처리돼있었는데 이동만 누락돼있었음) */
		m_Animations[iAnimIndex]->Update_TransformationMatrix(0.f, m_Bones, isLoop);

		vector_t vClipBaseRotation = m_Bones[m_iRootBoneIndex]->Get_Rotation();
		XMStoreFloat4(&m_vPrevRootRotation, vClipBaseRotation);
		XMStoreFloat4(&m_vClipBaseRotation, vClipBaseRotation);

		XMStoreFloat4(&m_vPrevRootTranslation, m_Bones[m_iRootBoneIndex]->Get_Translation());
	}

	m_isAnimLoop        = isLoop;
	m_iCurrentAnimIndex = iAnimIndex;
}

const char_t* CModel::Get_AnimationName(uint32_t iAnimIndex) const
{
	return m_Animations[iAnimIndex]->Get_Name();
}

f32_t CModel::Get_CurrentAnimProgress() const
{
	return m_Animations[m_iCurrentAnimIndex]->Get_Progress_Ratio();
}

void CModel::Clear_RootBoneRotation()
{
	m_Bones[m_iRootBoneIndex]->Clear_Y_Rotation();
	for (auto& pBone : m_Bones)
		pBone->Update_CombinedTransformationMatrix(m_Bones, XMLoadFloat4x4(&m_PreTransformMatrix));
}

void CModel::Set_OverlayAnimation(uint32_t iAnimIndex, const char_t* const* ppMaskBoneNames, uint32_t iNumMaskBones, const char_t* pAnchorBoneName)
{
	if (iAnimIndex >= m_iNumAnimations)
		return;

	if (m_iOverlayAnimIndex != static_cast<int32_t>(iAnimIndex))
	{
		m_iOverlayAnchorBoneIndex = -1;

		if (pAnchorBoneName)
		{
			for (uint32_t iBone = 0; iBone < static_cast<uint32_t>(m_Bones.size()); ++iBone)
			{
				if (m_Bones[iBone]->Compare_Name(pAnchorBoneName))
				{
					m_iOverlayAnchorBoneIndex = static_cast<int32_t>(iBone);
					break;
				}
			}
		}

		m_OverlayBoneMask.assign(m_Bones.size(), false);

		for (uint32_t i = 0; i < iNumMaskBones; ++i)
		{
			for (uint32_t iBone = 0; iBone < static_cast<uint32_t>(m_Bones.size()); ++iBone)
			{
				if (m_Bones[iBone]->Compare_Name(ppMaskBoneNames[i]))
					m_OverlayBoneMask[iBone] = true;
			}
		}

		/* 마스크된 본의 자식들도 마스크에 포함 (본 배열은 부모가 항상 자식보다 앞에 있음) */
		for (uint32_t iBone = 0; iBone < static_cast<uint32_t>(m_Bones.size()); ++iBone)
		{
			int32_t iParent = m_Bones[iBone]->Get_ParentBoneIndex();
			if (0 <= iParent && m_OverlayBoneMask[iParent])
				m_OverlayBoneMask[iBone] = true;
		}

		m_Animations[iAnimIndex]->Reset();
		m_iOverlayAnimIndex = static_cast<int32_t>(iAnimIndex);
		m_fOverlayWeight    = 0.f;
	}

	m_isOverlayActive = true;
}

void CModel::Set_RootMotionBone(const char_t* pBoneName)
{
	for (uint32_t i = 0; i < static_cast<uint32_t>(m_Bones.size()); ++i)
	{
		if (m_Bones[i]->Compare_Name(pBoneName))
		{
			m_iRootBoneIndex       = i;
			m_vPrevRootTranslation = {};
			return;
		}
	}
}

HRESULT CModel::Render(uint32_t iMeshIndex)
{
	if (FAILED(m_Meshes[iMeshIndex]->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_Meshes[iMeshIndex]->Render()))
		return E_FAIL;

	return S_OK;
}

bool_t CModel::Play_Animation(f32_t fTimeDelta, vector_t* pRootMotionDelta, vector_t* pRootMotionRotationDelta)
{
	if (m_Animations.empty())
		return false;

	bool_t bFinished = m_Animations[m_iCurrentAnimIndex]->Update_TransformationMatrix(fTimeDelta, m_Bones, m_isAnimLoop);

	if (m_isBlending)
	{
		m_fBlendElapsed += fTimeDelta;

		f32_t fWeight = m_fBlendElapsed / m_fBlendDuration;

		if (fWeight >= 1.f)
		{
			fWeight      = 1.f;
			m_isBlending = false;
		}

		for (uint32_t i = 0; i < static_cast<uint32_t>(m_Bones.size()); ++i)
			m_Bones[i]->Blend_TransformationMatrix(XMLoadFloat4x4(&m_BlendFromMatrices[i]), fWeight);
	}

	if (0 <= m_iOverlayAnimIndex)
	{
		constexpr f32_t fOverlayRampSpeed = 5.f;

		m_fOverlayWeight = m_isOverlayActive
			? min(1.f, m_fOverlayWeight + fOverlayRampSpeed * fTimeDelta)
			: max(0.f, m_fOverlayWeight - fOverlayRampSpeed * fTimeDelta);

		if (0.f < m_fOverlayWeight)
		{
			/* 오버레이가 현재 애니와 같으면 이미 전신이 재생 중이므로 건너뜀 (트랙 이중 진행 방지) */
			if (static_cast<uint32_t>(m_iOverlayAnimIndex) != m_iCurrentAnimIndex)
				m_Animations[m_iOverlayAnimIndex]->Update_TransformationMatrix_Masked(fTimeDelta, m_Bones, true, m_OverlayBoneMask, m_fOverlayWeight, m_iOverlayAnchorBoneIndex);
		}
		else
			m_iOverlayAnimIndex = -1;
	}

	if (pRootMotionDelta)
	{
		vector_t vCurTranslation = m_Bones[m_iRootBoneIndex]->Get_Translation();

		if (!bFinished)
		{
			vector_t vDelta = vCurTranslation - XMLoadFloat4(&m_vPrevRootTranslation);
			*pRootMotionDelta = XMVector3TransformNormal(vDelta, XMLoadFloat4x4(&m_PreTransformMatrix));
		}
		else
		{
			*pRootMotionDelta = XMVectorZero();
		}

		XMStoreFloat4(&m_vPrevRootTranslation, vCurTranslation);
		m_Bones[m_iRootBoneIndex]->Clear_Translation();
	}

	if (pRootMotionRotationDelta)
	{
		vector_t vCurRotation = m_Bones[m_iRootBoneIndex]->Get_Rotation();

		if (!bFinished)
			*pRootMotionRotationDelta = XMQuaternionMultiply(XMQuaternionInverse(XMLoadFloat4(&m_vPrevRootRotation)), vCurRotation);
		else
			*pRootMotionRotationDelta = XMQuaternionIdentity();

		XMStoreFloat4(&m_vPrevRootRotation, vCurRotation);
		m_Bones[m_iRootBoneIndex]->Set_Rotation(XMLoadFloat4(&m_vClipBaseRotation));
	}

	for (auto& pBone : m_Bones)
		pBone->Update_CombinedTransformationMatrix(m_Bones, XMLoadFloat4x4(&m_PreTransformMatrix));

	return bFinished;
}

HRESULT CModel::Bind_Material(shared_ptr<class CShader> pShader, const char_t* pConstantName, uint32_t iMeshIndex, TEXTURE eType, uint32_t iTextureIndex)
{
	uint32_t iMaterialIndex = m_Meshes[iMeshIndex]->Get_MaterialIndex();

	if (iMaterialIndex >= m_iNumMaterials)
		return E_FAIL;

	return m_Materials[iMaterialIndex]->Bind_Material(pShader, pConstantName, eType, iTextureIndex);
}

const string& CModel::Get_MaterialTexturePath(uint32_t iMeshIndex, TEXTURE eType) const
{
	static const string strEmpty;

	uint32_t iMaterialIndex = m_Meshes[iMeshIndex]->Get_MaterialIndex();

	if (iMaterialIndex >= m_iNumMaterials)
		return strEmpty;

	return m_Materials[iMaterialIndex]->Get_TexturePath(eType);
}

HRESULT CModel::Bind_BoneMatrices(shared_ptr<CShader> pShader, const char_t* pConstantName, uint32_t iMeshIndex)
{
	return m_Meshes[iMeshIndex]->Bind_BoneMatrices(pShader, pConstantName, m_Bones);
}

matrix_t CModel::Get_BoneMatrix(const char_t* pBoneName)
{
	auto iter = find_if(m_Bones.begin(), m_Bones.end(), [&](shared_ptr<CBone> pBone)->bool_t {
		return pBone->Compare_Name(pBoneName);
	});

	if (iter == m_Bones.end())
		return XMMatrixIdentity();

	return (*iter)->Get_CombinedTransformationMatrix();
}

HRESULT CModel::Ready_Animations(ifstream& file)
{
	for (uint32_t i = 0; i < m_iNumAnimations; ++i)
	{
		auto pAnimation = CAnimation::Create(file, m_Bones);
		if (!pAnimation)
			return E_FAIL;

		m_Animations.push_back(pAnimation);
	}

	return S_OK;
}

HRESULT CModel::Ready_Bones(ifstream& file)
{
	for (uint32_t i = 0; i < m_iNumBones; ++i)
	{
		auto pBone = CBone::Create(file);

		if (!pBone)
			return E_FAIL;

		if (pBone->Is_Root())
			m_iRootBoneIndex = i;

		m_Bones.push_back(pBone);
	}

	return S_OK;
}

HRESULT CModel::Ready_Meshes(ifstream& file)
{
	for (uint32_t i = 0; i < m_iNumMeshes; ++i)
	{
		auto pMesh = CMesh::Create(m_pDevice, m_pContext, m_eType, file, XMLoadFloat4x4(&m_PreTransformMatrix));

		if (!pMesh)
			return E_FAIL;

		m_Meshes.push_back(pMesh);
	}

	return S_OK;
}

HRESULT CModel::Ready_Materials(ifstream& file, const char_t* pModelFilePath)
{
	for (uint32_t i = 0; i < m_iNumMaterials; ++i)
	{
		auto pMaterial = CMaterial::Create(m_pDevice, m_pContext, file, pModelFilePath, m_eType);

		if (!pMaterial)
			return E_FAIL;

		m_Materials.push_back(pMaterial);
	}

	return S_OK;
}

unique_ptr<CModel> CModel::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix)
{
	auto pInstance = unique_ptr<CModel>(new CModel(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(pModelFilePath, PreTransformMatrix)))
	{
		MSG_BOX("Failed to Created: CModel");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CPrototype> CModel::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CPrototype>(new CModel(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned: CModel");
		return nullptr;
	}

	return pInstance;
}
