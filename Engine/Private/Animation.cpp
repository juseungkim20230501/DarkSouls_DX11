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
