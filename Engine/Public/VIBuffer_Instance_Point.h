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
		bool_t   isLoop;
		f32_t    fWiggleAmount = { 0.f };	/* 위아래로 뜨는 도중 좌우로 흔들리는 폭 */
		bool_t   bGrowWithLife = { false };	/* true면 수명에 따라 크기가 0에서 원래 크기로 커짐 */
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

public:
	void Update(f32_t fTimeDelta, f32_t fDegreePerSec);

private:
	float3_t m_vPivot = {};
	bool_t   m_isLoop = { false };
	f32_t    m_fWiggleAmount = { 0.f };
	bool_t   m_bGrowWithLife = { false };

	shared_ptr<f32_t[]>    m_pSpeeds        = { nullptr };	/* 인스턴스별 상승 속도 */
	shared_ptr<f32_t[]>    m_pSizes         = { nullptr };	/* 인스턴스별 원래 크기 (성장 계산의 기준값) */
	shared_ptr<f32_t[]>    m_pAngles        = { nullptr };	/* 인스턴스별 누적 회전각 */
	shared_ptr<f32_t[]>    m_pPhases        = { nullptr };	/* 인스턴스별 흔들림 위상 오프셋 */
	shared_ptr<float3_t[]> m_pBasePositions = { nullptr };	/* 인스턴스별 기준 스폰 위치 */

	shared_ptr<VTXINSTANCE_PARTICLE[]> m_pInstances = { nullptr };

public:
	static unique_ptr<CVIBuffer_Instance_Point> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, INSTANCE_DESC* pArg);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END