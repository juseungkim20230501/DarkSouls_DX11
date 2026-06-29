#pragma once

#include "Component.h"
#include "Engine_Defines.h"

NS_BEGIN(Engine)

class ENGINE_DLL CCollision final : public CComponent
{
private:
	CCollision(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CCollision();

public:
	virtual HRESULT Initialize_Prototype(const char_t* pCollisionDataFile, fmatrix_t PreTransformMatrix);
	virtual HRESULT Initialize(void* pArg) override;

public:
	uint32_t Add_Triangles(const vector<COLLISION_TRIANGLE>& Triangles);
	void     Remove_Triangles(uint32_t iBaseIndex, uint32_t iCount);
	bool_t   Raycast(fvector_t vOrigin, fvector_t vDirection, f32_t fMaxDistance, f32_t* pOutDistance = nullptr, const char_t** ppOutMaterial = nullptr);

#ifdef _DEBUG
public:
	HRESULT Render();
#endif

private:
	void Build_Grid();
	static int64_t Make_GridKey(int32_t iX, int32_t iY, int32_t iZ);

private:
	static constexpr f32_t					fGridCellSize = 2.f;

private:
	shared_ptr<vector<COLLISION_TRIANGLE>>		m_pTriangles = { nullptr };
	shared_ptr<unordered_map<int64_t, vector<int32_t>>>		m_pGridMap = { nullptr };
	vector<int32_t>								m_VisitedStamps;
	vector<bool>								m_Removed;
	int32_t										m_iRaycastCallID = {};

#ifdef _DEBUG
private:
	shared_ptr<class CVIBuffer_Collision>		m_pVIBuffer = { nullptr };
	shared_ptr<class CShader>					m_pShader = { nullptr };
#endif

public:
	static unique_ptr<CCollision> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pCollisionDataFile, fmatrix_t PreTransformMatrix);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
