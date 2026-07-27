#pragma once

#include "Client_Defines.h"
#include "Camera.h"

NS_BEGIN(Engine)
class CCollision;
NS_END

NS_BEGIN(Client)

class CCamera_Player final : public CCamera
{
public:
	typedef struct tagCameraPlayerDesc: public CCamera::CAMERA_DESC
	{
		const float4x4_t* pPlayerWorldMatrix = { nullptr };
		const float4_t*   pLockOnPoint = { nullptr };	/* 플레이어의 락온 지점 (w > 0 이면 락온 중) */
		f32_t fMouseSensor;
		f32_t fDistance;
		f32_t fHeight;
		shared_ptr<CCollision> pCollisionCom = { nullptr };
	} CAMERA_PLAYER_DESC;

private:
	CCamera_Player(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CCamera_Player();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_ZoneOverride(f32_t fDistance, f32_t fPitchLimitDown);
	void Start_Shake(f32_t fIntensity, f32_t fDuration);
	void Set_ExecutionCam();	/* 처형(앞/뒤잡) 중 매 프레임 호출: 허리 높이·근접·오른손 프레이밍 */

private:
	f32_t m_fMouseSensor = {};
	const float4x4_t* m_pPlayerWorldMatrix = { nullptr };
	const float4_t*   m_pLockOnPoint = { nullptr };
	f32_t m_fDistance = {};
	f32_t m_fHeight = {};
	f32_t m_fRotationPerSec = {};
	f32_t m_fYaw = {};
	f32_t m_fPitch = {};
	shared_ptr<CCollision> m_pCollisionCom = { nullptr };

private:
	bool_t m_isZoneOverrideActive = { false };
	f32_t  m_fZoneOverrideDistance = {};
	f32_t  m_fZoneOverridePitchLimitDown = {};
	f32_t  m_fCurDistance = {};
	f32_t  m_fCurPitchLimitDown = {};
	f32_t  m_fCurHeight = {};

private:
	f32_t m_fShakeIntensity = {};
	f32_t m_fShakeDuration  = {};
	f32_t m_fShakeRemaining = {};

	bool_t m_isExecCamActive = { false };

public:
	static unique_ptr<CCamera_Player> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END