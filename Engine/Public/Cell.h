#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CCell final
{
private:
	CCell(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CCell();

public:
	vector_t Get_Center() {
		vector_t		vCenter = {};
		for (size_t i = 0; i < 3; i++)
			vCenter += XMLoadFloat3(&m_vPoints[i]);

		return XMVectorSetW(vCenter / 3.f, 1.f);
	}
	uint32_t Get_Flag() const { return m_iFlag; }
	vector_t Get_Point(POINT ePoint)
	{
		return XMLoadFloat3(&m_vPoints[ETOUI(ePoint)]);
	}
	void Set_Neighbor(LINE eLine, shared_ptr<CCell> pNeighbor)
	{
		m_iNeighborIndices[ETOUI(eLine)] = pNeighbor->m_iIndex;
	}
	void Set_NeighborIndex(LINE eLine, int32_t iIndex)
	{
		m_iNeighborIndices[ETOUI(eLine)] = iIndex;
	}
	int32_t Get_NeighborIndex(LINE eLine) const
	{
		return m_iNeighborIndices[ETOUI(eLine)];
	}

public:
	HRESULT Initialize(const float3_t* pPoints, int32_t iIndex, uint32_t iFlag = 0);
	bool_t isIn(fvector_t vResultPos, int32_t* pNeighborIndex);
	bool_t Compare_Points(fvector_t vSourPoint, fvector_t vDestPoint);
	f32_t Compute_Height(fvector_t vPosition);

#ifdef _DEBUG
	HRESULT Render();
#endif // 

private:
	ComPtr<ID3D11Device> m_pDevice = {};
	ComPtr<ID3D11DeviceContext> m_pContext = {};

	float3_t m_vPoints[ETOUI(POINT::END)] = {};
	int32_t m_iIndex = { -1 };

	float3_t m_vNormals[ETOUI(LINE::END)] = {};

	int32_t m_iNeighborIndices[ETOUI(LINE::END)] = { -1, -1, -1 };

	float4_t m_vPlane = {};

	uint32_t m_iFlag = {};

#ifdef _DEBUG
private:
	shared_ptr<class CVIBuffer_Cell> m_pVIBuffer = { nullptr };
#endif // _DEBUG

public:
	static shared_ptr<CCell> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pCotnext, const float3_t* pPoints, int32_t iIndex, uint32_t iFlag = 0);
};

NS_END