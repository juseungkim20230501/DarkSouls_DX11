#pragma once

#include "VIBuffer_Instance.h"

NS_BEGIN(Engine)

/* 파티클 시뮬레이션은 클라이언트(CEffect_Particle)가 수행한다.
   이 버퍼는 CPU측 인스턴스 배열 보관과 GPU 업로드만 담당한다. */
class ENGINE_DLL CVIBuffer_Instance_Point : public CVIBuffer_Instance
{
private:
	CVIBuffer_Instance_Point(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CVIBuffer_Instance_Point();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;	/* pArg = uint32_t* (인스턴스 수) */
	virtual HRESULT Render() override;

public:
	virtual HRESULT Bind_Resources() override;

public:
	VTXINSTANCE_PARTICLE* Get_Instances() { return m_pInstances.get(); }
	uint32_t Get_NumInstances() const { return m_iNumInstances; }
	void Update_Buffer();	/* CPU 인스턴스 배열을 GPU 버퍼로 업로드 */

private:
	shared_ptr<VTXINSTANCE_PARTICLE[]> m_pInstances = { nullptr };

public:
	static unique_ptr<CVIBuffer_Instance_Point> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
