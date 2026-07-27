#pragma once

#include "Engine_Defines.h"

namespace FMOD
{
	class System;
	class Sound;
	class Channel;
}

NS_BEGIN(Engine)

class CSound_Manager final
{
private:
	CSound_Manager();

public:
	~CSound_Manager();

public:
	HRESULT Load_Sound(const wstring_t& strSoundTag, const wstring_t& strFilePath);
	void Play_Sound(const wstring_t& strSoundTag, f32_t fVolume = 1.f, bool_t isLoop = false);
	void Play_BGM(const wstring_t& strSoundTag, f32_t fVolume = 1.f);
	void Stop_Sound(const wstring_t& strSoundTag);
	void Stop_BGM();
	void Stop_All_Sounds();
	void Set_SoundVolume(const wstring_t& strSoundTag, f32_t fVolume);
	void Set_MasterVolume(f32_t fVolume);
	void Update();

public: /* 3D positional (정적 이미터: 위치 고정 루프 사운드) */
	HRESULT Load_Sound_3D(const wstring_t& strSoundTag, const wstring_t& strFilePath);
	void Play_Sound_3D(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume = 1.f, f32_t fMinDistance = 2.f, f32_t fMaxDistance = 20.f);
	void Play_Sound_3D_OneShot(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume = 1.f, f32_t fMinDistance = 2.f, f32_t fMaxDistance = 20.f);
	void Stop_3D_Sounds();
	void Update_Listener(const float3_t& vPosition, const float3_t& vForward, const float3_t& vUp);

public: /* 움직이는 3D 루프 이미터 (핸들 기반: 매 프레임 위치 갱신 필요) */
	uint32_t Play_Sound_3D_Looping(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume = 1.f, f32_t fMinDistance = 2.f, f32_t fMaxDistance = 20.f);
	void Update_Sound_3D(uint32_t iHandle, const float3_t& vWorldPos);
	void Stop_Sound_3D(uint32_t iHandle);

private:
	FMOD::System*							m_pSystem = { nullptr };
	map<const wstring_t, FMOD::Sound*>		m_Sounds;
	map<const wstring_t, FMOD::Channel*>	m_Channels;
	vector<FMOD::Channel*>					m_3DChannels;
	map<uint32_t, FMOD::Channel*>			m_MovingChannels;
	uint32_t								m_iNextHandle = { 1 };
	FMOD::Channel*							m_pBGMChannel = { nullptr };

private:
	HRESULT Initialize();
	FMOD::Sound* Find_Sound(const wstring_t& strSoundTag);

public:
	static unique_ptr<CSound_Manager> Create();
};

NS_END
