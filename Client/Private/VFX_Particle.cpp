#include "VFX_Particle.h"

#include "GameInstance.h"

CVFX_Particle::CVFX_Particle()
{
}

CVFX_Particle::~CVFX_Particle()
{
}

HRESULT CVFX_Particle::Initialize(const VFX_PARTICLE_DESC& desc)
{
	m_pShaderCom = dynamic_pointer_cast<CShader>(CGameInstance::Get().Clone_Prototype(desc.iPrototypeLevelIndex, desc.strShaderPrototypeTag));
	if (!m_pShaderCom)
		return E_FAIL;

	for (const auto& layerDesc : desc.Layers)
	{
		LAYER layer{};

		layer.pTextureCom = dynamic_pointer_cast<CTexture>(CGameInstance::Get().Clone_Prototype(desc.iPrototypeLevelIndex, layerDesc.strTexturePrototypeTag));
		if (!layer.pTextureCom)
			return E_FAIL;

		layer.pVIBufferCom = dynamic_pointer_cast<CVIBuffer_Instance_Point>(CGameInstance::Get().Clone_Prototype(desc.iPrototypeLevelIndex, layerDesc.strBufferPrototypeTag));
		if (!layer.pVIBufferCom)
			return E_FAIL;

		m_Layers.push_back(layer);
	}

	return S_OK;
}

void CVFX_Particle::Update(f32_t fTimeDelta, f32_t fDegreePerSec)
{
	for (auto& layer : m_Layers)
		layer.pVIBufferCom->Update(fTimeDelta, fDegreePerSec);
}

HRESULT CVFX_Particle::Render(shared_ptr<CTransform> pOwnerTransform)
{
	if (FAILED(pOwnerTransform->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vCamPosition", CGameInstance::Get().Get_CamPosition(), sizeof(float4_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &m_vColor, sizeof(float4_t))))
		return E_FAIL;

	for (auto& layer : m_Layers)
	{
		if (FAILED(layer.pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
			return E_FAIL;

		if (FAILED(layer.pVIBufferCom->Bind_Resources()))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(layer.pVIBufferCom->Render()))
			return E_FAIL;
	}

	return S_OK;
}

unique_ptr<CVFX_Particle> CVFX_Particle::Create(const VFX_PARTICLE_DESC& desc)
{
	auto pInstance = unique_ptr<CVFX_Particle>(new CVFX_Particle);

	if (FAILED(pInstance->Initialize(desc)))
	{
		MSG_BOX("Failed to Created: CVFX_Particle");
		return nullptr;
	}

	return pInstance;
}
