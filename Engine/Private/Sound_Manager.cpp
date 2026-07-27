#include "Sound_Manager.h"

#include "FMOD/fmod.hpp"

CSound_Manager::CSound_Manager()
{
}

CSound_Manager::~CSound_Manager()
{
	for (auto& Pair : m_Sounds)
		Pair.second->release();
	m_Sounds.clear();

	if (m_pSystem)
	{
		m_pSystem->close();
		m_pSystem->release();
	}
}

HRESULT CSound_Manager::Initialize()
{
	if (FMOD_OK != FMOD::System_Create(&m_pSystem))
		return E_FAIL;

	m_pSystem->setDSPBufferSize(512, 2);

	if (FMOD_OK != m_pSystem->init(64, FMOD_INIT_NORMAL, nullptr))
		return E_FAIL;

	return S_OK;
}

HRESULT CSound_Manager::Load_Sound(const wstring_t& strSoundTag, const wstring_t& strFilePath)
{
	if (nullptr != Find_Sound(strSoundTag))
		return E_FAIL;

	char szFilePath[MAX_PATH] = {};
	WideCharToMultiByte(CP_UTF8, 0, strFilePath.c_str(), -1, szFilePath, MAX_PATH, nullptr, nullptr);

	FMOD::Sound* pSound = { nullptr };
	if (FMOD_OK != m_pSystem->createSound(szFilePath, FMOD_DEFAULT, nullptr, &pSound))
		return E_FAIL;

	m_Sounds.emplace(strSoundTag, pSound);

	return S_OK;
}

void CSound_Manager::Play_Sound(const wstring_t& strSoundTag, f32_t fVolume, bool_t isLoop)
{
	auto pSound = Find_Sound(strSoundTag);
	if (!pSound)
		return;

	FMOD::Channel* pChannel = { nullptr };
	if (FMOD_OK != m_pSystem->playSound(pSound, nullptr, false, &pChannel))
		return;

	pChannel->setMode(isLoop ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF);
	pChannel->setVolume(fVolume);

	m_Channels[strSoundTag] = pChannel;
}

void CSound_Manager::Play_BGM(const wstring_t& strSoundTag, f32_t fVolume)
{
	Stop_BGM();

	auto pSound = Find_Sound(strSoundTag);
	if (!pSound)
		return;

	FMOD::Channel* pChannel = { nullptr };
	if (FMOD_OK != m_pSystem->playSound(pSound, nullptr, false, &pChannel))
		return;

	pChannel->setMode(FMOD_LOOP_NORMAL);
	pChannel->setVolume(fVolume);

	m_pBGMChannel = pChannel;
}

void CSound_Manager::Stop_Sound(const wstring_t& strSoundTag)
{
	auto iter = m_Channels.find(strSoundTag);
	if (iter == m_Channels.end())
		return;

	iter->second->stop();
	m_Channels.erase(iter);
}

void CSound_Manager::Stop_BGM()
{
	if (!m_pBGMChannel)
		return;

	m_pBGMChannel->stop();
	m_pBGMChannel = nullptr;
}

void CSound_Manager::Stop_All_Sounds()
{
	FMOD::ChannelGroup* pMasterGroup = { nullptr };
	m_pSystem->getMasterChannelGroup(&pMasterGroup);
	if (pMasterGroup)
		pMasterGroup->stop();

	m_Channels.clear();
	m_3DChannels.clear();
	m_MovingChannels.clear();
	m_pBGMChannel = nullptr;
}

HRESULT CSound_Manager::Load_Sound_3D(const wstring_t& strSoundTag, const wstring_t& strFilePath)
{
	if (nullptr != Find_Sound(strSoundTag))
		return E_FAIL;

	char szFilePath[MAX_PATH] = {};
	WideCharToMultiByte(CP_UTF8, 0, strFilePath.c_str(), -1, szFilePath, MAX_PATH, nullptr, nullptr);

	FMOD::Sound* pSound = { nullptr };
	if (FMOD_OK != m_pSystem->createSound(szFilePath, FMOD_3D | FMOD_3D_LINEARROLLOFF | FMOD_LOOP_NORMAL, nullptr, &pSound))
		return E_FAIL;

	m_Sounds.emplace(strSoundTag, pSound);

	return S_OK;
}

void CSound_Manager::Play_Sound_3D(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume, f32_t fMinDistance, f32_t fMaxDistance)
{
	auto pSound = Find_Sound(strSoundTag);
	if (!pSound)
		return;

	/* 위치/볼륨을 세팅하기 전 첫 프레임 오정위를 막기 위해 일시정지 상태로 시작 */
	FMOD::Channel* pChannel = { nullptr };
	if (FMOD_OK != m_pSystem->playSound(pSound, nullptr, true, &pChannel))
		return;

	FMOD_VECTOR vPos = { vWorldPos.x, vWorldPos.y, vWorldPos.z };
	FMOD_VECTOR vVel = { 0.f, 0.f, 0.f };

	pChannel->set3DAttributes(&vPos, &vVel);
	pChannel->set3DMinMaxDistance(fMinDistance, fMaxDistance);
	pChannel->setVolume(fVolume);
	pChannel->setPaused(false);

	m_3DChannels.push_back(pChannel);
}

void CSound_Manager::Play_Sound_3D_OneShot(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume, f32_t fMinDistance, f32_t fMaxDistance)
{
	/* 움직이는 이미터(적 등)의 짧은 원샷용: 트리거 순간 위치에 재생하고 방치.
	   비루프라 FMOD가 재생 완료 시 채널을 자동 회수하므로 추적하지 않는다. */
	auto pSound = Find_Sound(strSoundTag);
	if (!pSound)
		return;

	FMOD::Channel* pChannel = { nullptr };
	if (FMOD_OK != m_pSystem->playSound(pSound, nullptr, true, &pChannel))
		return;

	FMOD_VECTOR vPos = { vWorldPos.x, vWorldPos.y, vWorldPos.z };
	FMOD_VECTOR vVel = { 0.f, 0.f, 0.f };

	pChannel->setMode(FMOD_3D | FMOD_3D_LINEARROLLOFF | FMOD_LOOP_OFF);
	pChannel->set3DAttributes(&vPos, &vVel);
	pChannel->set3DMinMaxDistance(fMinDistance, fMaxDistance);
	pChannel->setVolume(fVolume);
	pChannel->setPaused(false);
}

void CSound_Manager::Stop_3D_Sounds()
{
	for (auto pChannel : m_3DChannels)
	{
		if (pChannel)
			pChannel->stop();
	}
	m_3DChannels.clear();

	for (auto& Pair : m_MovingChannels)
	{
		if (Pair.second)
			Pair.second->stop();
	}
	m_MovingChannels.clear();
}

uint32_t CSound_Manager::Play_Sound_3D_Looping(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume, f32_t fMinDistance, f32_t fMaxDistance)
{
	auto pSound = Find_Sound(strSoundTag);
	if (!pSound)
		return 0;

	FMOD::Channel* pChannel = { nullptr };
	if (FMOD_OK != m_pSystem->playSound(pSound, nullptr, true, &pChannel))
		return 0;

	FMOD_VECTOR vPos = { vWorldPos.x, vWorldPos.y, vWorldPos.z };
	FMOD_VECTOR vVel = { 0.f, 0.f, 0.f };

	pChannel->setMode(FMOD_3D | FMOD_3D_LINEARROLLOFF | FMOD_LOOP_NORMAL);
	pChannel->set3DAttributes(&vPos, &vVel);
	pChannel->set3DMinMaxDistance(fMinDistance, fMaxDistance);
	pChannel->setVolume(fVolume);
	pChannel->setPaused(false);

	uint32_t iHandle = m_iNextHandle++;
	m_MovingChannels[iHandle] = pChannel;
	return iHandle;
}

void CSound_Manager::Update_Sound_3D(uint32_t iHandle, const float3_t& vWorldPos)
{
	auto iter = m_MovingChannels.find(iHandle);
	if (iter == m_MovingChannels.end())
		return;

	FMOD_VECTOR vPos = { vWorldPos.x, vWorldPos.y, vWorldPos.z };
	FMOD_VECTOR vVel = { 0.f, 0.f, 0.f };
	iter->second->set3DAttributes(&vPos, &vVel);
}

void CSound_Manager::Stop_Sound_3D(uint32_t iHandle)
{
	auto iter = m_MovingChannels.find(iHandle);
	if (iter == m_MovingChannels.end())
		return;

	iter->second->stop();
	m_MovingChannels.erase(iter);
}

void CSound_Manager::Update_Listener(const float3_t& vPosition, const float3_t& vForward, const float3_t& vUp)
{
	FMOD_VECTOR vPos = { vPosition.x, vPosition.y, vPosition.z };
	FMOD_VECTOR vVel = { 0.f, 0.f, 0.f };
	FMOD_VECTOR vFwd = { vForward.x, vForward.y, vForward.z };
	FMOD_VECTOR vUpVec = { vUp.x, vUp.y, vUp.z };

	m_pSystem->set3DListenerAttributes(0, &vPos, &vVel, &vFwd, &vUpVec);
}

void CSound_Manager::Set_SoundVolume(const wstring_t& strSoundTag, f32_t fVolume)
{
	auto iter = m_Channels.find(strSoundTag);
	if (iter == m_Channels.end())
		return;

	iter->second->setVolume(fVolume);
}

void CSound_Manager::Set_MasterVolume(f32_t fVolume)
{
	FMOD::ChannelGroup* pMasterGroup = { nullptr };
	m_pSystem->getMasterChannelGroup(&pMasterGroup);
	if (pMasterGroup)
		pMasterGroup->setVolume(fVolume);
}

void CSound_Manager::Update()
{
	m_pSystem->update();
}

FMOD::Sound* CSound_Manager::Find_Sound(const wstring_t& strSoundTag)
{
	auto iter = m_Sounds.find(strSoundTag);

	if (iter == m_Sounds.end())
		return nullptr;

	return iter->second;
}

unique_ptr<CSound_Manager> CSound_Manager::Create()
{
	auto pInstance = unique_ptr<CSound_Manager>(new CSound_Manager());

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Create : CSound_Manager");
		return nullptr;
	}

	return pInstance;
}
