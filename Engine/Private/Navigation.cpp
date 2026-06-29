#include "Navigation.h"
#include "Cell.h"

#include "GameInstance.h"

CNavigation::CNavigation(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CComponent { pDevice, pContext }
{
}

CNavigation::~CNavigation()
{
}

HRESULT CNavigation::Initialize_Prototype(const char_t* pNavigationDataFiles, fmatrix_t PreTransformMatrix, const char_t* pNeighborDataFile)
{
	FILE* fp = nullptr;
	fopen_s(&fp, pNavigationDataFiles, "rb");
	if (!fp)
		return E_FAIL;

	uint32_t iNumCells = 0;
	fread(&iNumCells, sizeof(uint32_t), 1, fp);

	for (uint32_t i = 0; i < iNumCells; ++i)
	{
		NAV_CELL navCell{};
		fread(&navCell, sizeof(NAV_CELL), 1, fp);

		float3_t vPoints[ETOUI(POINT::END)] = { navCell.vPointA, navCell.vPointB, navCell.vPointC };

		for (uint32_t p = 0; p < ETOUI(POINT::END); ++p)
		{
			XMStoreFloat3(&vPoints[p],
				XMVector3TransformCoord(XMLoadFloat3(&vPoints[p]), PreTransformMatrix));
		}

		auto pCell = CCell::Create(m_pDevice, m_pContext, vPoints, static_cast<int32_t>(i), navCell.iFlag);
		if (!pCell)
		{
			fclose(fp);
			return E_FAIL;
		}

		m_Cells.push_back(pCell);
	}

	fclose(fp);

	if (FAILED(nullptr == pNeighborDataFile ? SetUp_Neighbors() : SetUp_Neighbors(pNeighborDataFile)))
		return E_FAIL;

#ifdef _DEBUG
	m_pShader = CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_Cell.hlsl"), VTXPOS::Elements, VTXPOS::iNumElements);
	if (nullptr == m_pShader)
		return E_FAIL;
#endif

	return S_OK;
}

HRESULT CNavigation::Initialize(void* pArg)
{
	if (!pArg)
		return S_OK;

	auto pDesc = static_cast<NAVIGATION_DESC*>(pArg);

	if (m_Cells.size() <= pDesc->iStartCellIndex)
		return E_FAIL;

	m_iCurrentCellIndex = pDesc->iStartCellIndex;
	m_pTargetTransformCom = pDesc->pTransformCom;

	m_pTargetTransformCom->Set_State(STATE::POSITION, m_Cells[m_iCurrentCellIndex]->Get_Center());

	return S_OK;
}

HRESULT CNavigation::SetUp_Neighbors()
{
	for (auto& pSourCell : m_Cells)
	{
		for (auto& pDestCell : m_Cells)
		{
			if (pSourCell == pDestCell)
				continue;

			if (true == pDestCell->Compare_Points(pSourCell->Get_Point(POINT::A), pSourCell->Get_Point(POINT::B)))
				pSourCell->Set_Neighbor(LINE::AB, pDestCell);

			if (true == pDestCell->Compare_Points(pSourCell->Get_Point(POINT::B), pSourCell->Get_Point(POINT::C)))
				pSourCell->Set_Neighbor(LINE::BC, pDestCell);

			if (true == pDestCell->Compare_Points(pSourCell->Get_Point(POINT::C), pSourCell->Get_Point(POINT::A)))
				pSourCell->Set_Neighbor(LINE::CA, pDestCell);
		}
	}

	return S_OK;
}

HRESULT CNavigation::SetUp_Neighbors(const char_t* pNeighborDataFile)
{
	FILE* fp = nullptr;
	fopen_s(&fp, pNeighborDataFile, "rb");
	if (!fp)
		return E_FAIL;

	for (auto& pCell : m_Cells)
	{
		for (uint32_t i = 0; i < ETOUI(LINE::END); ++i)
		{
			int32_t iNeighborIndex = -1;
			fread(&iNeighborIndex, sizeof(int32_t), 1, fp);
			pCell->Set_NeighborIndex(static_cast<LINE>(i), iNeighborIndex);
		}
	}

	fclose(fp);
	return S_OK;
}

bool_t CNavigation::isMove(fvector_t vResultPos)
{
	int32_t iVisited[iMaxSearchCells] = {};
	int32_t iVisitedCount = 0;

	int32_t iQueue[iMaxSearchCells] = {};
	int32_t iQueueHead = 0;
	int32_t iQueueTail = 0;

	iQueue[iQueueTail++] = m_iCurrentCellIndex;
	iVisited[iVisitedCount++] = m_iCurrentCellIndex;

	while (iQueueHead < iQueueTail)
	{
		int32_t iCellIndex = iQueue[iQueueHead++];
		int32_t iNeighborIndex = { -1 };

		if (m_Cells[iCellIndex]->isIn(vResultPos, &iNeighborIndex))
		{
			m_iCurrentCellIndex = iCellIndex;
			return true;
		}

		for (uint32_t i = 0; i < ETOUI(LINE::END); ++i)
		{
			int32_t iNextIndex = m_Cells[iCellIndex]->Get_NeighborIndex(static_cast<LINE>(i));

			if (-1 == iNextIndex || iQueueTail >= iMaxSearchCells)
				continue;

			bool_t isAlreadyVisited = false;

			for (int32_t v = 0; v < iVisitedCount; ++v)
			{
				if (iVisited[v] == iNextIndex)
				{
					isAlreadyVisited = true;
					break;
				}
			}

			if (isAlreadyVisited)
				continue;

			iQueue[iQueueTail++] = iNextIndex;
			iVisited[iVisitedCount++] = iNextIndex;
		}
	}

	return false;
}

void CNavigation::SetUp_OnNavigation(shared_ptr<class CTransform> pTargetTransform)
{
	vector_t vPosition = pTargetTransform->Get_State(STATE::POSITION);

	vPosition = XMVectorSetY(vPosition, m_Cells[m_iCurrentCellIndex]->Compute_Height(vPosition));

	pTargetTransform->Set_State(STATE::POSITION, vPosition);
}

#ifdef _DEBUG
HRESULT CNavigation::Render()
{
	float4x4_t WorldMatirx = {};
	XMStoreFloat4x4(&WorldMatirx, XMMatrixIdentity());

	if (FAILED(m_pShader->Bind_Matrix("g_WorldMatrix", &WorldMatirx)))
		return E_FAIL;

	if (FAILED(m_pShader->Bind_Matrix("g_ViewMatrix", CGameInstance::Get().Get_Transform(D3DTS::VIEW))))
		return E_FAIL;

	if (FAILED(m_pShader->Bind_Matrix("g_ProjMatrix", CGameInstance::Get().Get_Transform(D3DTS::PROJ))))
		return E_FAIL;

	static const float4_t s_FlagColors[ETOUI(CELLFLAG::END)] =
	{
		float4_t(0.f,  1.f,  0.f,  1.f), // DEFAULT
		float4_t(1.f,  1.f,  0.f,  1.f), // EXIT
		float4_t(1.f,  0.5f, 0.f,  1.f), // FLOOR_BENEATH_WALL
		float4_t(0.4f, 0.4f, 0.4f, 1.f), // WALL
		float4_t(0.f,  0.f,  1.f,  1.f), // DOOR
		float4_t(1.f,  0.f,  1.f,  1.f), // LADDER
		float4_t(1.f,  1.f,  1.f,  1.f), // DEGENERATE
		float4_t(0.f,  1.f,  1.f,  1.f), // LARGE_SPACE
		float4_t(0.5f, 0.f,  0.f,  1.f), // BLOCK_EXIT
	};

	for (int32_t i = 0; i < static_cast<int32_t>(m_Cells.size()); ++i)
	{
		float4_t vColor = (i == m_iCurrentCellIndex)
			? float4_t(1.f, 0.f, 0.f, 1.f)
			: s_FlagColors[m_Cells[i]->Get_Flag()];

		m_pShader->Bind_RawValue("g_vColor", &vColor, sizeof(float4_t));

		m_pShader->Begin(0);
		m_Cells[i]->Render();
	}

	return S_OK;
}
#endif // _DEBUG

unique_ptr<CNavigation> CNavigation::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pNavigationDataFiles, fmatrix_t PreTransformMatrix, const char_t* pNeighborDataFile)
{
	auto pInstance = unique_ptr<CNavigation>(new CNavigation(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype(pNavigationDataFiles, PreTransformMatrix, pNeighborDataFile)))
	{
		MSG_BOX("Failed to Created : CNavigation");
		return nullptr;
	}

	return move(pInstance);
}

shared_ptr<CPrototype> CNavigation::Clone(void* pArg)
{
	auto pInstance = unique_ptr<CNavigation>(new CNavigation(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CNavigation");
		return nullptr;
	}

	return pInstance;
}
