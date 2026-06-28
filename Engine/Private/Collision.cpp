#include "Collision.h"

#include "VIBuffer_Collision.h"
#include "GameInstance.h"

CCollision::CCollision(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CComponent { pDevice, pContext }
{
}

CCollision::~CCollision()
{
}

HRESULT CCollision::Initialize_Prototype(const char_t* pCollisionDataFile, fmatrix_t PreTransformMatrix)
{
	FILE* fp = nullptr;
	fopen_s(&fp, pCollisionDataFile, "rb");
	if (!fp)
		return E_FAIL;

	uint32_t iNumTriangles = 0;
	fread(&iNumTriangles, sizeof(uint32_t), 1, fp);

	m_pTriangles = make_shared<vector<COLLISION_TRIANGLE>>(iNumTriangles);
	fread(m_pTriangles->data(), sizeof(COLLISION_TRIANGLE), iNumTriangles, fp);

	fclose(fp);

	for (auto& tri : *m_pTriangles)
	{
		XMStoreFloat3(&tri.vPointA, XMVector3TransformCoord(XMLoadFloat3(&tri.vPointA), PreTransformMatrix));
		XMStoreFloat3(&tri.vPointB, XMVector3TransformCoord(XMLoadFloat3(&tri.vPointB), PreTransformMatrix));
		XMStoreFloat3(&tri.vPointC, XMVector3TransformCoord(XMLoadFloat3(&tri.vPointC), PreTransformMatrix));
	}

	m_VisitedStamps.assign(iNumTriangles, -1);

	Build_Grid();

#ifdef _DEBUG
	uint32_t iNumVertices = iNumTriangles * 3;

	vector<VTXPOS> Vertices(iNumVertices);

	for (uint32_t i = 0; i < iNumTriangles; ++i)
	{
		Vertices[i * 3 + 0].vPosition = (*m_pTriangles)[i].vPointA;
		Vertices[i * 3 + 1].vPosition = (*m_pTriangles)[i].vPointB;
		Vertices[i * 3 + 2].vPosition = (*m_pTriangles)[i].vPointC;
	}

	m_pVIBuffer = CVIBuffer_Collision::Create(m_pDevice, m_pContext, Vertices.data(), iNumVertices);
	if (nullptr == m_pVIBuffer)
		return E_FAIL;

	m_pShader = CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_Cell.hlsl"), VTXPOS::Elements, VTXPOS::iNumElements);
	if (nullptr == m_pShader)
		return E_FAIL;
#endif

	return S_OK;
}

HRESULT CCollision::Initialize(void* pArg)
{
	return S_OK;
}

int64_t CCollision::Make_GridKey(int32_t iX, int32_t iY, int32_t iZ)
{
	constexpr int64_t iBias = 1 << 20;

	int64_t iGX = static_cast<int64_t>(iX) + iBias;
	int64_t iGY = static_cast<int64_t>(iY) + iBias;
	int64_t iGZ = static_cast<int64_t>(iZ) + iBias;

	return (iGX << 42) | (iGY << 21) | iGZ;
}

void CCollision::Build_Grid()
{
	m_pGridMap = make_shared<unordered_map<int64_t, vector<int32_t>>>();

	for (int32_t i = 0; i < static_cast<int32_t>(m_pTriangles->size()); ++i)
	{
		const auto& tri = (*m_pTriangles)[i];

		f32_t fMinX = (min)((min)(tri.vPointA.x, tri.vPointB.x), tri.vPointC.x);
		f32_t fMaxX = (max)((max)(tri.vPointA.x, tri.vPointB.x), tri.vPointC.x);
		f32_t fMinY = (min)((min)(tri.vPointA.y, tri.vPointB.y), tri.vPointC.y);
		f32_t fMaxY = (max)((max)(tri.vPointA.y, tri.vPointB.y), tri.vPointC.y);
		f32_t fMinZ = (min)((min)(tri.vPointA.z, tri.vPointB.z), tri.vPointC.z);
		f32_t fMaxZ = (max)((max)(tri.vPointA.z, tri.vPointB.z), tri.vPointC.z);

		int32_t iMinGX = static_cast<int32_t>(floorf(fMinX / fGridCellSize));
		int32_t iMaxGX = static_cast<int32_t>(floorf(fMaxX / fGridCellSize));
		int32_t iMinGY = static_cast<int32_t>(floorf(fMinY / fGridCellSize));
		int32_t iMaxGY = static_cast<int32_t>(floorf(fMaxY / fGridCellSize));
		int32_t iMinGZ = static_cast<int32_t>(floorf(fMinZ / fGridCellSize));
		int32_t iMaxGZ = static_cast<int32_t>(floorf(fMaxZ / fGridCellSize));

		for (int32_t gx = iMinGX; gx <= iMaxGX; ++gx)
		{
			for (int32_t gy = iMinGY; gy <= iMaxGY; ++gy)
			{
				for (int32_t gz = iMinGZ; gz <= iMaxGZ; ++gz)
				{
					(*m_pGridMap)[Make_GridKey(gx, gy, gz)].push_back(i);
				}
			}
		}
	}
}

uint32_t CCollision::Add_Triangles(const vector<COLLISION_TRIANGLE>& Triangles)
{
	int32_t iBaseIndex = static_cast<int32_t>(m_pTriangles->size());

	for (const auto& tri : Triangles)
		m_pTriangles->push_back(tri);

	m_VisitedStamps.resize(m_pTriangles->size(), -1);

	for (int32_t i = iBaseIndex; i < static_cast<int32_t>(m_pTriangles->size()); ++i)
	{
		const auto& tri = (*m_pTriangles)[i];

		f32_t fMinX = (min)((min)(tri.vPointA.x, tri.vPointB.x), tri.vPointC.x);
		f32_t fMaxX = (max)((max)(tri.vPointA.x, tri.vPointB.x), tri.vPointC.x);
		f32_t fMinY = (min)((min)(tri.vPointA.y, tri.vPointB.y), tri.vPointC.y);
		f32_t fMaxY = (max)((max)(tri.vPointA.y, tri.vPointB.y), tri.vPointC.y);
		f32_t fMinZ = (min)((min)(tri.vPointA.z, tri.vPointB.z), tri.vPointC.z);
		f32_t fMaxZ = (max)((max)(tri.vPointA.z, tri.vPointB.z), tri.vPointC.z);

		int32_t iMinGX = static_cast<int32_t>(floorf(fMinX / fGridCellSize));
		int32_t iMaxGX = static_cast<int32_t>(floorf(fMaxX / fGridCellSize));
		int32_t iMinGY = static_cast<int32_t>(floorf(fMinY / fGridCellSize));
		int32_t iMaxGY = static_cast<int32_t>(floorf(fMaxY / fGridCellSize));
		int32_t iMinGZ = static_cast<int32_t>(floorf(fMinZ / fGridCellSize));
		int32_t iMaxGZ = static_cast<int32_t>(floorf(fMaxZ / fGridCellSize));

		for (int32_t gx = iMinGX; gx <= iMaxGX; ++gx)
			for (int32_t gy = iMinGY; gy <= iMaxGY; ++gy)
				for (int32_t gz = iMinGZ; gz <= iMaxGZ; ++gz)
					(*m_pGridMap)[Make_GridKey(gx, gy, gz)].push_back(i);
	}

#ifdef _DEBUG
	uint32_t iNumTriangles = static_cast<uint32_t>(m_pTriangles->size());
	uint32_t iNumVertices  = iNumTriangles * 3;
	vector<VTXPOS> Vertices(iNumVertices);
	for (uint32_t i = 0; i < iNumTriangles; ++i)
	{
		Vertices[i * 3 + 0].vPosition = (*m_pTriangles)[i].vPointA;
		Vertices[i * 3 + 1].vPosition = (*m_pTriangles)[i].vPointB;
		Vertices[i * 3 + 2].vPosition = (*m_pTriangles)[i].vPointC;
	}
	m_pVIBuffer = CVIBuffer_Collision::Create(m_pDevice, m_pContext, Vertices.data(), iNumVertices);
#endif

	return static_cast<uint32_t>(iBaseIndex);
}

void CCollision::Remove_Triangles(uint32_t iBaseIndex, uint32_t iCount)
{
	if (iBaseIndex >= static_cast<uint32_t>(m_pTriangles->size()))
		return;

	uint32_t iEnd = min(iBaseIndex + iCount, static_cast<uint32_t>(m_pTriangles->size()));
	m_pTriangles->erase(m_pTriangles->begin() + iBaseIndex, m_pTriangles->begin() + iEnd);

	m_VisitedStamps.assign(m_pTriangles->size(), -1);
	Build_Grid();

#ifdef _DEBUG
	uint32_t iNumTriangles = static_cast<uint32_t>(m_pTriangles->size());
	uint32_t iNumVertices  = iNumTriangles * 3;
	vector<VTXPOS> Vertices(iNumVertices);
	for (uint32_t i = 0; i < iNumTriangles; ++i)
	{
		Vertices[i * 3 + 0].vPosition = (*m_pTriangles)[i].vPointA;
		Vertices[i * 3 + 1].vPosition = (*m_pTriangles)[i].vPointB;
		Vertices[i * 3 + 2].vPosition = (*m_pTriangles)[i].vPointC;
	}
	m_pVIBuffer = CVIBuffer_Collision::Create(m_pDevice, m_pContext, Vertices.data(), iNumVertices);
#endif
}

bool_t CCollision::Raycast(fvector_t vOrigin, fvector_t vDirection, f32_t fMaxDistance, f32_t* pOutDistance, const char_t** ppOutMaterial)
{
	constexpr f32_t fEpsilon = 1e-6f;

	vector_t vDir = XMVector3Normalize(vDirection);
	vector_t vEnd = vOrigin + vDir * fMaxDistance;

	float3_t vO = {}, vE = {};
	XMStoreFloat3(&vO, vOrigin);
	XMStoreFloat3(&vE, vEnd);

	int32_t iMinGX = static_cast<int32_t>(floorf((min)(vO.x, vE.x) / fGridCellSize)) - 1;
	int32_t iMaxGX = static_cast<int32_t>(floorf((max)(vO.x, vE.x) / fGridCellSize)) + 1;
	int32_t iMinGY = static_cast<int32_t>(floorf((min)(vO.y, vE.y) / fGridCellSize)) - 1;
	int32_t iMaxGY = static_cast<int32_t>(floorf((max)(vO.y, vE.y) / fGridCellSize)) + 1;
	int32_t iMinGZ = static_cast<int32_t>(floorf((min)(vO.z, vE.z) / fGridCellSize)) - 1;
	int32_t iMaxGZ = static_cast<int32_t>(floorf((max)(vO.z, vE.z) / fGridCellSize)) + 1;

	++m_iRaycastCallID;

	bool_t isHit = false;
	f32_t fClosestDistance = fMaxDistance;
	const char_t* pHitMaterial = nullptr;

	for (int32_t gx = iMinGX; gx <= iMaxGX; ++gx)
	{
		for (int32_t gy = iMinGY; gy <= iMaxGY; ++gy)
		{
			for (int32_t gz = iMinGZ; gz <= iMaxGZ; ++gz)
			{
				auto iter = m_pGridMap->find(Make_GridKey(gx, gy, gz));
				if (iter == m_pGridMap->end())
					continue;

				for (int32_t iTriIndex : iter->second)
				{
					if (m_VisitedStamps[iTriIndex] == m_iRaycastCallID)
						continue;

					m_VisitedStamps[iTriIndex] = m_iRaycastCallID;

					const auto& tri = (*m_pTriangles)[iTriIndex];

					vector_t vA = XMLoadFloat3(&tri.vPointA);
					vector_t vB = XMLoadFloat3(&tri.vPointB);
					vector_t vC = XMLoadFloat3(&tri.vPointC);

					vector_t vEdge1 = vB - vA;
					vector_t vEdge2 = vC - vA;
					vector_t vPVec = XMVector3Cross(vDir, vEdge2);

					f32_t fDet = XMVectorGetX(XMVector3Dot(vEdge1, vPVec));
					if (-fEpsilon < fDet && fDet < fEpsilon)
						continue;

					f32_t fInvDet = 1.f / fDet;
					vector_t vTVec = vOrigin - vA;

					f32_t fU = XMVectorGetX(XMVector3Dot(vTVec, vPVec)) * fInvDet;
					if (fU < 0.f || fU > 1.f)
						continue;

					vector_t vQVec = XMVector3Cross(vTVec, vEdge1);

					f32_t fV = XMVectorGetX(XMVector3Dot(vDir, vQVec)) * fInvDet;
					if (fV < 0.f || fU + fV > 1.f)
						continue;

					f32_t fDistance = XMVectorGetX(XMVector3Dot(vEdge2, vQVec)) * fInvDet;
					if (fDistance < fEpsilon || fDistance > fClosestDistance)
						continue;

					fClosestDistance = fDistance;
					pHitMaterial = tri.szMaterial;
					isHit = true;
				}
			}
		}
	}

	if (isHit)
	{
		if (pOutDistance)
			*pOutDistance = fClosestDistance;

		if (ppOutMaterial)
			*ppOutMaterial = pHitMaterial;
	}

	return isHit;
}

#ifdef _DEBUG
HRESULT CCollision::Render()
{
	float4x4_t WorldMatrix = {};
	XMStoreFloat4x4(&WorldMatrix, XMMatrixIdentity());

	if (FAILED(m_pShader->Bind_Matrix("g_WorldMatrix", &WorldMatrix)))
		return E_FAIL;

	if (FAILED(m_pShader->Bind_Matrix("g_ViewMatrix", CGameInstance::Get().Get_Transform(D3DTS::VIEW))))
		return E_FAIL;

	if (FAILED(m_pShader->Bind_Matrix("g_ProjMatrix", CGameInstance::Get().Get_Transform(D3DTS::PROJ))))
		return E_FAIL;

	float4_t vColor = float4_t(1.f, 0.f, 1.f, 1.f);
	m_pShader->Bind_RawValue("g_vColor", &vColor, sizeof(float4_t));

	m_pShader->Begin(0);

	if (FAILED(m_pVIBuffer->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pVIBuffer->Render()))
		return E_FAIL;

	return S_OK;
}
#endif // _DEBUG

unique_ptr<CCollision> CCollision::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pCollisionDataFile, fmatrix_t PreTransformMatrix)
{
	auto pInstance = unique_ptr<CCollision>(new CCollision(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(pCollisionDataFile, PreTransformMatrix)))
	{
		MSG_BOX("Failed to Created : CCollision");
		return nullptr;
	}

	return move(pInstance);
}

shared_ptr<CPrototype> CCollision::Clone(void* pArg)
{
	auto pInstance = unique_ptr<CCollision>(new CCollision(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CCollision");
		return nullptr;
	}

	return pInstance;
}
