#include "Map.h"

#include "GameInstance.h"

CMap::CMap(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CMap::~CMap()
{
}

HRESULT CMap::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CMap::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	auto pDesc = static_cast<MAP_DESC*>(pArg);

	if (FAILED(Ready_Components(pDesc->strModelPrototypeTag)))
		return E_FAIL;

	m_isBlend = pDesc->isBlend;
	m_isPriorityBackground = pDesc->isPriorityBackground;

	if (m_isPriorityBackground)
		Ready_BlendMeshMask();

	return S_OK;
}

void CMap::Priority_Update(f32_t fTimeDelta)
{
}

void CMap::Update(f32_t fTimeDelta)
{
}

void CMap::Late_Update(f32_t fTimeDelta)
{
	if (m_isPriorityBackground)
	{
		m_RenderQueue.push_back(RENDERGROUP::PRIORITY);
		CGameInstance::Get().Add_RenderObject(RENDERGROUP::PRIORITY, static_pointer_cast<CGameObject>(shared_from_this()));

		if (m_bHasBlendMesh)
		{
			m_RenderQueue.push_back(RENDERGROUP::BLEND);
			CGameInstance::Get().Add_RenderObject(RENDERGROUP::BLEND, static_pointer_cast<CGameObject>(shared_from_this()));
		}

		return;
	}

	CGameInstance::Get().Add_RenderObject(m_isBlend ? RENDERGROUP::BLEND : RENDERGROUP::NONBLEND,
		static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CMap::Render()
{
	if (m_isPriorityBackground)
		return Render_PriorityBackground();

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; ++i)
	{
		m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0);

		if (m_isBlend)
		{
			if (FAILED(m_pShaderCom->Begin(1)))
				return E_FAIL;
		}
		else
		{
			if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_NormalTexture", i, TEXTURE::NORMAL, 0)))
				m_pShaderCom->Bind_Texture("g_NormalTexture", nullptr);
			if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_SpecularTexture", i, TEXTURE::SPECULAR, 0)))
				m_pShaderCom->Bind_Texture("g_SpecularTexture", nullptr);
			if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_LightMapTexture", i, TEXTURE::LIGHTMAP, 0)))
				m_pShaderCom->Bind_Texture("g_LightMapTexture", nullptr);

			if (FAILED(m_pShaderCom->Begin(0)))
				return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

void CMap::Ready_BlendMeshMask()
{
	uint32_t iNumMeshes = m_pModelCom->Get_NumMeshes();
	m_IsBlendMesh.resize(iNumMeshes, false);

	for (uint32_t i = 0; i < iNumMeshes; ++i)
	{
		const string& strDiffuse = m_pModelCom->Get_MaterialTexturePath(i, TEXTURE::DIFFUSE);

		if (string::npos != strDiffuse.find("cloud"))
		{
			m_IsBlendMesh[i] = true;
			m_bHasBlendMesh = true;
		}
	}
}

HRESULT CMap::Render_PriorityBackground()
{
	if (m_RenderQueue.empty())
		return E_FAIL;

	RENDERGROUP eGroup = m_RenderQueue.front();
	m_RenderQueue.erase(m_RenderQueue.begin());

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	bool_t isBlendPass = (RENDERGROUP::BLEND == eGroup);
	uint32_t iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; ++i)
	{
		if (m_IsBlendMesh[i] != isBlendPass)
			continue;

		m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0);

		if (FAILED(m_pShaderCom->Begin(isBlendPass ? 1 : 2)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CMap::Ready_Components(const wstring_t& strModelPrototypeTag)
{
	/* For. Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMapMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For. Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), strModelPrototypeTag,
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CMap::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CMap> CMap::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CMap>(new CMap(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CMap");

	return move(pInstance);
}

shared_ptr<CPrototype> CMap::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CMap>(new CMap(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CMap");

	return pInstance;
}
