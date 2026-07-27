#include "Channel.h"
#include "Bone.h"

CChannel::CChannel()
{
}

CChannel::~CChannel()
{
}

HRESULT CChannel::Initialize(ifstream& file, const vector<shared_ptr<class CBone>>& Bones)
{
	CHANNEL_HEADER header{};
	file.read(reinterpret_cast<char*>(&header), sizeof(CHANNEL_HEADER));

	strcpy_s(m_szName, header.szName);
	m_iNumKeyFrames = header.iNumKeyFrames;

	m_KeyFrames.resize(m_iNumKeyFrames);
	file.read(reinterpret_cast<char*>(m_KeyFrames.data()), sizeof(KEYFRAME) * m_iNumKeyFrames);

	auto iter = find_if(Bones.begin(), Bones.end(), [&](shared_ptr<class CBone> pBone)->bool_t {
		++m_iBoneIndex;
		return pBone->Compare_Name(m_szName);
	});

	if (iter == Bones.end())
		return E_FAIL;

	return S_OK;
}

void CChannel::Update_TransformationMatrix(f32_t fCurrentTrackPosition, const vector<shared_ptr<class CBone>>& Bones, uint32_t* pLeftKeyFrameIndex)
{
	Bones[m_iBoneIndex]->Update_TransformationMatrix(Compute_TransformationMatrix(fCurrentTrackPosition, pLeftKeyFrameIndex));
}

matrix_t CChannel::Compute_TransformationMatrix(f32_t fCurrentTrackPosition, uint32_t* pLeftKeyFrameIndex)
{
	if (0.f == fCurrentTrackPosition)
		(*pLeftKeyFrameIndex) = 0;

	KEYFRAME LastKeyFrame = m_KeyFrames.back();

	vector_t vScale{}, vRotation{}, vTranslation{};

	if (fCurrentTrackPosition >= LastKeyFrame.fTrackPosition)
	{
		vScale       = XMLoadFloat3(&LastKeyFrame.vScale);
		vRotation    = XMLoadFloat4(&LastKeyFrame.vRotation);
		vTranslation = XMVectorSetW(XMLoadFloat3(&LastKeyFrame.vTranslation), 1.f);
	}
	else
	{
		while (fCurrentTrackPosition >= m_KeyFrames[(*pLeftKeyFrameIndex) + 1].fTrackPosition)
			++(*pLeftKeyFrameIndex);

		f32_t fRatio = (fCurrentTrackPosition - m_KeyFrames[(*pLeftKeyFrameIndex)].fTrackPosition) /
			           (m_KeyFrames[(*pLeftKeyFrameIndex) + 1].fTrackPosition - m_KeyFrames[(*pLeftKeyFrameIndex)].fTrackPosition);

		vector_t vLeftScale       = XMLoadFloat3(&m_KeyFrames[(*pLeftKeyFrameIndex)].vScale);
		vector_t vRightScale      = XMLoadFloat3(&m_KeyFrames[(*pLeftKeyFrameIndex) + 1].vScale);
		vector_t vLeftRotation    = XMLoadFloat4(&m_KeyFrames[(*pLeftKeyFrameIndex)].vRotation);
		vector_t vRightRotation   = XMLoadFloat4(&m_KeyFrames[(*pLeftKeyFrameIndex) + 1].vRotation);
		vector_t vLeftTranslation = XMVectorSetW(XMLoadFloat3(&m_KeyFrames[(*pLeftKeyFrameIndex)].vTranslation), 1.f);
		vector_t vRightTranslation = XMVectorSetW(XMLoadFloat3(&m_KeyFrames[(*pLeftKeyFrameIndex) + 1].vTranslation), 1.f);

		vScale       = XMVectorLerp(vLeftScale, vRightScale, fRatio);
		vRotation    = XMQuaternionSlerp(vLeftRotation, vRightRotation, fRatio);
		vTranslation = XMVectorLerp(vLeftTranslation, vRightTranslation, fRatio);
	}

	return XMMatrixAffineTransformation(vScale, XMVectorSet(0.f, 0.f, 0.f, 1.f), vRotation, vTranslation);
}

shared_ptr<CChannel> CChannel::Create(ifstream& file, const vector<shared_ptr<class CBone>>& Bones)
{
	auto pInstance = shared_ptr<CChannel>(new CChannel());

	if (FAILED(pInstance->Initialize(file, Bones)))
	{
		MSG_BOX("Failed to Created : CChannel");
		return nullptr;
	}

	return pInstance;
}
