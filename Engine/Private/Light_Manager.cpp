#include "Light_Manager.h"

#include "Light.h"
#include "GameInstance.h"

CLight_Manager::CLight_Manager()
{
}

CLight_Manager::~CLight_Manager()
{
}

LIGHT_DESC* CLight_Manager::Get_LightDesc(uint32_t iIndex)
{
	if (iIndex >= m_Lights.size())
		return nullptr;

	auto iter = m_Lights.begin();
	advance(iter, iIndex);

	return (*iter)->Get_LightDesc();
}

HRESULT CLight_Manager::Add_Light(const LIGHT_DESC& LightDesc)
{
	auto pLight = CLight::Create(LightDesc);

	if (!pLight)
		return E_FAIL;

	m_Lights.push_back(move(pLight));

	return S_OK;
}

HRESULT CLight_Manager::Render_Lights(shared_ptr<class CShader> pShader, shared_ptr<class CVIBuffer_Rect> pVIBuffer)
{
	for (auto& pLight : m_Lights)
	{
		const LIGHT_DESC* pDesc = pLight->Get_LightDesc();

		/* Point lights: skip if the influence sphere (position + range) is outside the frustum. Directional lights always render. */
		if (LIGHT::POINT == pDesc->eType)
		{
			float3_t vPos = { pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z };
			if (false == CGameInstance::Get().isIn_Frustum_World(vPos, pDesc->fRange))
				continue;
		}

		if (FAILED(pLight->Render(pShader, pVIBuffer)))
			return E_FAIL;
	}

	return S_OK;
}

unique_ptr<CLight_Manager> CLight_Manager::Create()
{
	return unique_ptr<CLight_Manager>(new CLight_Manager());
}