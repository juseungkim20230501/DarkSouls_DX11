#include "Torch.h"

#include "GameInstance.h"
#include "Effect_Particle.h"

CTorch::CTorch(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CTorch::~CTorch()
{
}

HRESULT CTorch::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTorch::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (pArg)
	{
		auto pDesc = static_cast<TORCH_DESC*>(pArg);
		m_vColor = pDesc->vColor;
		m_fScale = pDesc->fScale;
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	if (FAILED(Ready_Effect()))
		return E_FAIL;

	if (FAILED(Ready_Light()))
		return E_FAIL;

	float3_t vPos;
	XMStoreFloat3(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	CGameInstance::Get().Play_Sound_3D(TEXT("SE_torch"), vPos, 0.6f, 2.f, 10.f);

	return S_OK;
}

void CTorch::Priority_Update(f32_t fTimeDelta)
{
}

void CTorch::Update(f32_t fTimeDelta)
{
	if (m_pEffect)
		m_pEffect->Update(fTimeDelta);
}

void CTorch::Late_Update(f32_t fTimeDelta)
{
	if (m_pEffect)
		m_pEffect->Late_Update(fTimeDelta);
}

HRESULT CTorch::Render()
{
	return S_OK;
}

void CTorch::Set_Color(float4_t vColor)
{
	m_vColor = vColor;

	if (m_pEffect)
		m_pEffect->Set_Color(vColor);
}

HRESULT CTorch::Ready_Effect()
{
	CEffect_Particle::PARTICLE_DESC eDesc{};
	eDesc.iPrototypeLevelIndex = ETOUI(LEVEL::GAMEPLAY);
	eDesc.pOwnerTransform = m_pTransformCom;

	CEffect_Particle::PARTICLE_LAYER_DESC layer{};
	layer.strTextureTag = TEXT("Prototype_Component_Texture_Torch");
	layer.iNumInstances = 1;
	layer.iPassIndex = 0;
	layer.vColor = m_vColor;
	layer.isLoop = true;
	layer.vSize = { m_fScale, m_fScale };
	layer.vLifeTime = { 0.8f, 0.8f };
	layer.iNumCols = 8;
	layer.iNumRows = 4;
	eDesc.Layers.push_back(layer);

	m_pEffect = dynamic_pointer_cast<CEffect_Particle>(CGameInstance::Get().Clone_Prototype(
		ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Effect_Particle"), &eDesc));
	if (!m_pEffect)
		return E_FAIL;

	return S_OK;
}

HRESULT CTorch::Ready_Light()
{
	LIGHT_DESC LightDesc{};

	LightDesc.eType = LIGHT::POINT;
	XMStoreFloat4(&LightDesc.vPosition, m_pTransformCom->Get_State(STATE::POSITION));
	LightDesc.fRange = 5.f;
	LightDesc.vDiffuse = float4_t(1.f, 0.55f, 0.22f, 1.f);
	LightDesc.vAmbient = float4_t(0.05f, 0.03f, 0.01f, 1.f);
	LightDesc.vSpecular = float4_t(0.3f, 0.2f, 0.1f, 1.f);

	if (FAILED(CGameInstance::Get().Add_Light(LightDesc)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CTorch> CTorch::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CTorch>(new CTorch(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CTorch");
	
	return move(pInstance);
}

shared_ptr<CPrototype> CTorch::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CTorch>(new CTorch(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CTorch");

	return pInstance;
}