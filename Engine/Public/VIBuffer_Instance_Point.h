#pragma once

#include "VIBuffer_Instance.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_Instance_Point : public CVIBuffer_Instance
{
public:
	typedef struct tagInstanceParticleDesc : CVIBuffer_Instance::INSTANCE_DESC
	{
		float3_t vPivot;
		float2_t vSpeed;
		float2_t vLifeTime;
		bool_t isLoop;
	} INSTANCE_PARTICLE_DESC;

private:
	CVIBuffer_Instance_Point(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CVIBuffer_Instance_Point();

public:
	virtual HRESULT Initialize_Prototype(INSTANCE_DESC* pArg);
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Render() override;

public:
	virtual HRESULT Bind_Resources() override;

private:
	float3_t m_vPivot = {};
	bool_t m_isLoop = { false };
	shared_ptr<f32_t[]> m_pSpeeds = { nullptr };
	shared_ptr<VTXINSTANCE_PARTICLE[]> m_pInstances = { nullptr };

public:
	static unique_ptr<CVIBuffer_Instance_Point> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, INSTANCE_DESC* pArg);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END