#include "Effect_Particle.h"

#include "GameInstance.h"

CEffect_Particle::CEffect_Particle(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CEffect { pDevice, pContext }
{
}

CEffect_Particle::~CEffect_Particle()
{
}

HRESULT CEffect_Particle::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CEffect_Particle::Initialize(void* pArg)
{
	if (!pArg)
		return E_FAIL;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	const PARTICLE_DESC* pDesc = static_cast<const PARTICLE_DESC*>(pArg);

	m_pShaderCom = dynamic_pointer_cast<CShader>(CGameInstance::Get().Clone_Prototype(
		pDesc->iPrototypeLevelIndex, TEXT("Prototype_Component_Shader_VtxInstanceParticlePoint")));
	if (!m_pShaderCom)
		return E_FAIL;

	m_Layers.reserve(pDesc->Layers.size());

	for (const auto& LayerDesc : pDesc->Layers)
	{
		LAYER Layer{};
		Layer.Desc = LayerDesc;

		Layer.pTextureCom = dynamic_pointer_cast<CTexture>(CGameInstance::Get().Clone_Prototype(
			pDesc->iPrototypeLevelIndex, LayerDesc.strTextureTag));
		if (!Layer.pTextureCom)
			return E_FAIL;

		uint32_t iNumInstances = LayerDesc.iNumInstances;
		Layer.pVIBufferCom = dynamic_pointer_cast<CVIBuffer_Instance_Point>(CGameInstance::Get().Clone_Prototype(
			pDesc->iPrototypeLevelIndex, TEXT("Prototype_Component_VIBuffer_Instance_Point"), &iNumInstances));
		if (!Layer.pVIBufferCom)
			return E_FAIL;

		Layer.Particles.resize(iNumInstances);

		for (auto& Particle : Layer.Particles)
			Respawn_Particle(Layer.Desc, Particle);

		m_Layers.push_back(move(Layer));
	}

	return S_OK;
}

void CEffect_Particle::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);

	if (m_hasOwner && m_pOwnerTransform.expired())
	{
		m_hasOwner = false;

		/* 루프 레이어는 스스로 끝나지 않으므로 오너와 함께 소멸. 원샷은 마지막 위치에서 마무리. */
		for (auto& Layer : m_Layers)
		{
			if (Layer.Desc.isLoop)
			{
				Set_Dead();
				return;
			}
		}
	}

	bool_t isAlive = false;

	for (auto& Layer : m_Layers)
	{
		if (Update_Layer(Layer, fTimeDelta))
			isAlive = true;
	}

	if (!isAlive)
		Set_Dead();
}

HRESULT CEffect_Particle::Render()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vCamPosition", CGameInstance::Get().Get_CamPosition(), sizeof(float4_t))))
		return E_FAIL;

	for (auto& Layer : m_Layers)
	{
		if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &Layer.Desc.vColor, sizeof(float4_t))))
			return E_FAIL;

		float2_t vFadeRatio = float2_t(Layer.Desc.fFadeInRatio, Layer.Desc.fFadeOutRatio);
		if (FAILED(m_pShaderCom->Bind_RawValue("g_vFadeRatio", &vFadeRatio, sizeof(float2_t))))
			return E_FAIL;

		float2_t vSheetSize = float2_t(static_cast<f32_t>(Layer.Desc.iNumCols), static_cast<f32_t>(Layer.Desc.iNumRows));
		if (FAILED(m_pShaderCom->Bind_RawValue("g_vSheetSize", &vSheetSize, sizeof(float2_t))))
			return E_FAIL;

		if (FAILED(Layer.pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
			return E_FAIL;

		if (FAILED(Layer.pVIBufferCom->Bind_Resources()))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(Layer.Desc.iPassIndex)))
			return E_FAIL;

		if (FAILED(Layer.pVIBufferCom->Render()))
			return E_FAIL;
	}

	return S_OK;
}

void CEffect_Particle::Set_Color(float4_t vColor)
{
	for (auto& Layer : m_Layers)
		Layer.Desc.vColor = vColor;
}

bool_t CEffect_Particle::Update_Layer(LAYER& Layer, f32_t fTimeDelta)
{
	VTXINSTANCE_PARTICLE* pInstances = Layer.pVIBufferCom->Get_Instances();
	const PARTICLE_LAYER_DESC& Desc = Layer.Desc;

	bool_t hasAlive = false;

	for (size_t i = 0; i < Layer.Particles.size(); i++)
	{
		PARTICLE& Particle = Layer.Particles[i];

		Particle.fElapsed += fTimeDelta;

		if (Particle.fElapsed >= Particle.fMaxLife)
		{
			if (Desc.isLoop)
				Respawn_Particle(Desc, Particle);
			else
			{
				/* 죽은 파티클은 크기 0으로 감춘다 */
				pInstances[i].vRight = float4_t(0.f, 0.f, 0.f, 0.f);
				pInstances[i].vUp = float4_t(0.f, 0.f, 0.f, 0.f);
				pInstances[i].vLook = float4_t(0.f, 0.f, 0.f, 0.f);
				pInstances[i].vLifeTime = float2_t(Particle.fMaxLife, Particle.fMaxLife);
				continue;
			}
		}

		hasAlive = true;

		vector_t vVelocity = XMLoadFloat3(&Particle.vVelocity) + XMLoadFloat3(&Desc.vAccel) * fTimeDelta;
		XMStoreFloat3(&Particle.vVelocity, vVelocity);

		vector_t vPosition = XMLoadFloat3(&Particle.vPosition) + vVelocity * fTimeDelta;
		XMStoreFloat3(&Particle.vPosition, vPosition);

		Particle.fAngle += XMConvertToRadians(Particle.fRotSpeed) * fTimeDelta;

		f32_t fLifeRatio = (Particle.fMaxLife > 0.f) ? min(1.f, Particle.fElapsed / Particle.fMaxLife) : 0.f;
		f32_t fScale = Particle.fSize * (Desc.fStartScale + (Desc.fEndScale - Desc.fStartScale) * fLifeRatio);

		f32_t fCos = cosf(Particle.fAngle);
		f32_t fSin = sinf(Particle.fAngle);

		XMStoreFloat4(&pInstances[i].vRight, XMVectorSet(fCos, fSin, 0.f, 0.f) * fScale);
		XMStoreFloat4(&pInstances[i].vUp, XMVectorSet(-fSin, fCos, 0.f, 0.f) * fScale);
		XMStoreFloat4(&pInstances[i].vLook, XMVectorSet(0.f, 0.f, 1.f, 0.f) * fScale);

		f32_t fWiggle = (Desc.fWiggleAmount != 0.f) ? sinf(Particle.fElapsed * 4.f + Particle.fPhase) * Desc.fWiggleAmount : 0.f;

		pInstances[i].vTranslation = float4_t(Particle.vPosition.x + fWiggle, Particle.vPosition.y, Particle.vPosition.z, 1.f);
		pInstances[i].vLifeTime = float2_t(Particle.fElapsed, Particle.fMaxLife);
	}

	Layer.pVIBufferCom->Update_Buffer();

	return hasAlive || Desc.isLoop;
}

void CEffect_Particle::Respawn_Particle(const PARTICLE_LAYER_DESC& Desc, PARTICLE& Particle)
{
	Particle.vPosition = float3_t(
		CGameInstance::Get().Random(Desc.vCenter.x - Desc.vRange.x * 0.5f, Desc.vCenter.x + Desc.vRange.x * 0.5f),
		CGameInstance::Get().Random(Desc.vCenter.y - Desc.vRange.y * 0.5f, Desc.vCenter.y + Desc.vRange.y * 0.5f),
		CGameInstance::Get().Random(Desc.vCenter.z - Desc.vRange.z * 0.5f, Desc.vCenter.z + Desc.vRange.z * 0.5f));

	/* 원뿔 퍼짐이 적용된 진행 방향 */
	vector_t vDirection = XMLoadFloat3(&Desc.vDirection);

	if (XMVectorGetX(XMVector3LengthSq(vDirection)) > 0.f)
	{
		vDirection = XMVector3Normalize(vDirection);

		if (Desc.fSpreadAngle > 0.f)
		{
			f32_t fPolar = XMConvertToRadians(CGameInstance::Get().Random(0.f, Desc.fSpreadAngle));
			f32_t fAzimuth = CGameInstance::Get().Random(0.f, XM_2PI);

			vector_t vAxis = (fabsf(XMVectorGetY(vDirection)) < 0.99f) ? XMVectorSet(0.f, 1.f, 0.f, 0.f) : XMVectorSet(1.f, 0.f, 0.f, 0.f);
			vector_t vRight = XMVector3Normalize(XMVector3Cross(vAxis, vDirection));
			vector_t vUp = XMVector3Cross(vDirection, vRight);

			vDirection = vDirection * cosf(fPolar) + (vRight * cosf(fAzimuth) + vUp * sinf(fAzimuth)) * sinf(fPolar);
		}
	}

	XMStoreFloat3(&Particle.vVelocity, vDirection * CGameInstance::Get().Random(Desc.vSpeed.x, Desc.vSpeed.y));

	Particle.fSize = CGameInstance::Get().Random(Desc.vSize.x, Desc.vSize.y);
	/* fAngle은 리셋하지 않는다 - 루프 재스폰 시 자전이 튀지 않도록 누적 유지 */
	Particle.fRotSpeed = CGameInstance::Get().Random(Desc.vRotSpeed.x, Desc.vRotSpeed.y);
	Particle.fPhase = CGameInstance::Get().Random(0.f, XM_2PI);
	Particle.fMaxLife = CGameInstance::Get().Random(Desc.vLifeTime.x, Desc.vLifeTime.y);
	Particle.fElapsed = 0.f;
}

unique_ptr<CEffect_Particle> CEffect_Particle::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CEffect_Particle>(new CEffect_Particle(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created: CEffect_Particle");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<CPrototype> CEffect_Particle::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CEffect_Particle>(new CEffect_Particle(*this));

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned: CEffect_Particle");
		return nullptr;
	}

	return pInstance;
}
