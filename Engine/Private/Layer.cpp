#include "Layer.h"

CLayer::CLayer()
{
}

CLayer::~CLayer()
{
}

HRESULT CLayer::Add_GameObject(shared_ptr<CGameObject> pGameObject)
{
	if (!pGameObject)
		return E_FAIL;

	m_GameObjects.push_back(pGameObject);

	return S_OK;
}

HRESULT CLayer::Remove_GameObject(const shared_ptr<CGameObject>& pGameObject)
{
	auto iter = find(m_GameObjects.begin(), m_GameObjects.end(), pGameObject);

	if (iter == m_GameObjects.end())
		return E_FAIL;

	m_GameObjects.erase(iter);

	return S_OK;
}

void CLayer::Priority_Update(f32_t fTimeDelta)
{
	for (auto& pGameObject : m_GameObjects)
	{
		if (pGameObject)
			pGameObject->Priority_Update(fTimeDelta);
	}
}

void CLayer::Update(f32_t fTimeDelta)
{
	for (auto& pGameObject : m_GameObjects)
	{
		if (pGameObject)
			pGameObject->Update(fTimeDelta);
	}
}

void CLayer::Late_Update(f32_t fTimeDelta)
{
	for (auto& pGameObject : m_GameObjects)
	{
		if (pGameObject)
			pGameObject->Late_Update(fTimeDelta);
	}
}

shared_ptr<CLayer> CLayer::Create()
{
	return shared_ptr<CLayer>(new CLayer());
}