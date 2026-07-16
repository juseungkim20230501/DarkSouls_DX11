#include "Animation.h"
#include "Channel.h"
#include "Bone.h"

CAnimation::CAnimation()
{
}

CAnimation::~CAnimation()
{
}

HRESULT CAnimation::Initialize(ifstream& file, const vector<shared_ptr<class CBone>>& Bones)
{
	ANIMATION_HEADER header{};
	file.read(reinterpret_cast<char*>(&header), sizeof(ANIMATION_HEADER));

	strcpy_s(m_szName, header.szName);
	m_fDuration      = header.fDuration;
	m_fTickPerSecond = header.fTickPerSecond * 2.f;
	m_iNumChannels   = header.iNumChannels;

	for (uint32_t i = 0; i < m_iNumChannels; ++i)
	{
		auto pChannel = CChannel::Create(file, Bones);
		if (!pChannel)
			return E_FAIL;

		m_Channels.push_back(pChannel);
	}

	m_iLeftKeyFrameIndices.resize(m_iNumChannels, 0);

	return S_OK;
}

bool_t CAnimation::Update_TransformationMatrix(f32_t fTimeDelta, const vector<shared_ptr<class CBone>>& Bones, bool_t isLoop)
{
	m_fCurrentTrackPosition += m_fTickPerSecond * fTimeDelta;

	bool_t bFinished = false;
	if (m_fCurrentTrackPosition >= m_fDuration)
	{
		bFinished = true;
		if (isLoop)
			m_fCurrentTrackPosition = 0.f;
		else
			m_fCurrentTrackPosition = m_fDuration;
	}

	for (uint32_t i = 0; i < m_iNumChannels; ++i)
		m_Channels[i]->Update_TransformationMatrix(m_fCurrentTrackPosition, Bones, &m_iLeftKeyFrameIndices[i]);

	return bFinished;
}

void CAnimation::Update_TransformationMatrix_Masked(f32_t fTimeDelta, const vector<shared_ptr<class CBone>>& Bones, bool_t isLoop, const vector<bool_t>& BoneMask, f32_t fWeight, int32_t iAnchorBoneIndex)
{
	m_fCurrentTrackPosition += m_fTickPerSecond * fTimeDelta;

	if (m_fCurrentTrackPosition >= m_fDuration)
		m_fCurrentTrackPosition = isLoop ? 0.f : m_fDuration;

	matrix_t AnchorCorrection = XMMatrixIdentity();
	bool_t   hasAnchor = false;

	if (0 <= iAnchorBoneIndex)
	{
		for (uint32_t i = 0; i < m_iNumChannels; ++i)
		{
			if (m_Channels[i]->Get_BoneIndex() == iAnchorBoneIndex)
			{
				matrix_t AnchorOverlayMatrix = m_Channels[i]->Compute_TransformationMatrix(m_fCurrentTrackPosition, &m_iLeftKeyFrameIndices[i]);
				AnchorCorrection = XMMatrixInverse(nullptr, AnchorOverlayMatrix) * Bones[iAnchorBoneIndex]->Get_TransformationMatrix();
				hasAnchor = true;
				break;
			}
		}
	}

	for (uint32_t i = 0; i < m_iNumChannels; ++i)
	{
		int32_t iBoneIndex = m_Channels[i]->Get_BoneIndex();

		if (0 > iBoneIndex || false == BoneMask[iBoneIndex])
			continue;

		matrix_t OverlayMatrix = m_Channels[i]->Compute_TransformationMatrix(m_fCurrentTrackPosition, &m_iLeftKeyFrameIndices[i]);

		int32_t iParent = Bones[iBoneIndex]->Get_ParentBoneIndex();
		if (hasAnchor && (0 > iParent || false == BoneMask[iParent]))
			OverlayMatrix = OverlayMatrix * AnchorCorrection;

		if (1.f <= fWeight)
		{
			Bones[iBoneIndex]->Update_TransformationMatrix(OverlayMatrix);
		}
		else
		{
			float4x4_t BaseMatrix{};
			XMStoreFloat4x4(&BaseMatrix, Bones[iBoneIndex]->Get_TransformationMatrix());

			Bones[iBoneIndex]->Update_TransformationMatrix(OverlayMatrix);
			Bones[iBoneIndex]->Blend_TransformationMatrix(XMLoadFloat4x4(&BaseMatrix), fWeight);
		}
	}
}

shared_ptr<CAnimation> CAnimation::Create(ifstream& file, const vector<shared_ptr<class CBone>>& Bones)
{
	auto pInstance = shared_ptr<CAnimation>(new CAnimation());

	if (FAILED(pInstance->Initialize(file, Bones)))
	{
		MSG_BOX("Failed to Created : CAnimation");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CAnimation> CAnimation::Clone()
{
	auto pInstance = shared_ptr<CAnimation>(new CAnimation(*this));

	pInstance->m_fCurrentTrackPosition = 0.f;
	fill(pInstance->m_iLeftKeyFrameIndices.begin(), pInstance->m_iLeftKeyFrameIndices.end(), 0u);

	return pInstance;
}
