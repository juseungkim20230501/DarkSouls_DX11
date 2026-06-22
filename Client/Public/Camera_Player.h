#pragma once

#include "Client_Defines.h"
#include "Camera.h"

NS_BEGIN(Client)

class CCamera_Player final : public CCamera
{
public:
	typedef struct tagCameraPlayerDesc: public CCamera::CAMERA_DESC
	{
		shared_ptr<CTransform> pPlayerTransform;
		f32_t fMouseSensor;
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

private:
	f32_t m_fMouseSensor = {};

public:
	static unique_ptr<CCamera_Player> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END