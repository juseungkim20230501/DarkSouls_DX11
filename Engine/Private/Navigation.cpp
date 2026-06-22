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

#ifdef _DEBUG
	m_pShader = CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_Cell.hlsl"), VTXPOS::Elements, VTXPOS::iNumElements);
	if (nullptr == m_pShader)
		return E_FAIL;
#endif

	return S_OK;
}

HRESULT CNavigation::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CNavigation::SetUp_Neighbors()
{
	return S_OK;
}

HRESULT CNavigation::SetUp_Neighbors(const char_t* pNeighborDataFile)
{
	return S_OK;
}

bool_t CNavigation::isMove(fvector_t vResultPos)
{
	return bool_t();
}

void CNavigation::SetUp_OnNavigation(shared_ptr<class CTransform> pTargetTransform)
{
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

	float4_t		vColor = {};

	if (-1 != m_iCurrentCellIndex)
	{
		vColor = float4_t(1.f, 0.f, 0.f, 1.f);

		m_pShader->Bind_RawValue("g_vColor", &vColor, sizeof(float4_t));

		m_pShader->Begin(0);
		m_Cells[m_iCurrentCellIndex]->Render();
	}
	else
	{
		vColor = float4_t(0.f, 1.f, 0.f, 1.f);

		m_pShader->Bind_RawValue("g_vColor", &vColor, sizeof(float4_t));

		m_pShader->Begin(0);
		for (auto& pCell : m_Cells)
			pCell->Render();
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
