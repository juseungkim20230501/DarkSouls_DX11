#pragma once

#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_Cell final : public CVIBuffer
{
private:
	CVIBuffer_Cell(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CVIBuffer_Cell();

public:
	virtual HRESULT Initialize_Prototype(const float3_t* pPoints);
	virtual HRESULT Initialize(void* pArg) override;

public:
	static unique_ptr<CVIBuffer_Cell> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const float3_t* pPoints);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END