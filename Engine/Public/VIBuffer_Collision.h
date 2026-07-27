#pragma once

#include "VIBuffer.h"
#include "Engine_Struct.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_Collision final : public CVIBuffer
{
private:
	CVIBuffer_Collision(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CVIBuffer_Collision();

public:
	virtual HRESULT Initialize_Prototype(const VTXPOS* pVertices, uint32_t iNumVertices);
	virtual HRESULT Initialize(void* pArg) override;

public:
	static unique_ptr<CVIBuffer_Collision> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const VTXPOS* pVertices, uint32_t iNumVertices);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
