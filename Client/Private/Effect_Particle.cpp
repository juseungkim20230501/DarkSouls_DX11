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

	/* 소프트 파티클용 씬 깊이. 파티클은 BLEND 그룹이라 지형(NONBLEND)의 깊이가 이미 채워진 뒤 렌더된다 */
	if (FAILED(CGameInstance::Get().Bind_RT_SRV(TEXT("Target_Depth"), m_pShaderCom, "g_DepthTexture")))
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

void CEffect_Particle::Stop_Emit()
{
	/* 루프를 끄면 죽은 파티클을 재스폰하지 않는다. 살아있는 파티클이 모두 수명을 다하면
	   Update_Layer가 false를 반환하고 Update가 Set_Dead로 이펙트를 종료한다. */
	for (auto& Layer : m_Layers)
		Layer.Desc.isLoop = false;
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

		/* vRight.w는 포인트(0,0,0)라 위치 계산에 안 쓰이므로 고정 프레임 인덱스 전달용으로 재활용 (-1이면 셰이더가 수명 비율로 시트 재생) */
		pInstances[i].vRight.w = Particle.fFrame;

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

	if (Desc.isStaticFrame)
	{
		f32_t fNumFrames = static_cast<f32_t>(Desc.iNumRows * Desc.iNumCols);
		Particle.fFrame = floorf(CGameInstance::Get().Random(0.f, fNumFrames));
		Particle.fFrame = min(Particle.fFrame, fNumFrames - 1.f);
	}
	else
		Particle.fFrame = -1.f;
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

namespace Client
{
	void Spawn_BloodEffect(const float3_t& vHitPos)
	{
		CEffect_Particle::PARTICLE_DESC Desc{};
		Desc.iPrototypeLevelIndex = ETOUI(LEVEL::GAMEPLAY);

		/* one-shot fading sheet */
		CEffect_Particle::PARTICLE_LAYER_DESC Layer{};
		Layer.strTextureTag = TEXT("Prototype_Component_Texture_Blood");
		Layer.iNumInstances = 1;
		Layer.iPassIndex    = 1;						/* alpha blend - blood should not glow */
		Layer.isLoop        = false;
		Layer.vSize         = float2_t(0.5f, 0.5f);
		Layer.vLifeTime     = float2_t(0.6f, 0.6f);
		Layer.fFadeOutRatio = 1.f;
		Desc.Layers.push_back(Layer);

		/* point blood: many small droplets bursting out and falling with gravity */
		CEffect_Particle::PARTICLE_LAYER_DESC Splatter{};
		Splatter.strTextureTag = TEXT("Prototype_Component_Texture_Blood_2");
		Splatter.iNumInstances = 40;
		Splatter.iPassIndex    = 1;
		Splatter.isLoop        = false;
		Splatter.vSize         = float2_t(0.03f, 0.05f);
		Splatter.vLifeTime     = float2_t(0.3f, 0.6f);
		Splatter.vDirection    = float3_t(0.f, 1.f, 0.f);
		Splatter.fSpreadAngle  = 90.f;
		Splatter.vSpeed        = float2_t(1.5f, 3.5f);
		Splatter.vAccel        = float3_t(0.f, -6.f, 0.f);
		Splatter.fFadeOutRatio = 0.4f;
		Desc.Layers.push_back(Splatter);

		shared_ptr<CGameObject> pEffect;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Effect_Particle"),
			ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Effect"), &Desc, &pEffect)))
			return;

		pEffect->Get_Transform()->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&vHitPos), 1.f));
	}

	void Spawn_ImpactEffect(const float3_t& vGroundPos)
	{
		CEffect_Particle::PARTICLE_DESC Desc{};
		Desc.iPrototypeLevelIndex = ETOUI(LEVEL::GAMEPLAY);

		/* 먼지 구름: 단일 빌보드, 8x7 시트를 수명 동안 재생 */
		CEffect_Particle::PARTICLE_LAYER_DESC Dust{};
		Dust.strTextureTag = TEXT("Prototype_Component_Texture_Dust");
		Dust.iNumInstances = 1;
		Dust.iPassIndex    = 1;							/* alpha blend - 먼지는 발광하지 않음 */
		Dust.isLoop        = false;
		Dust.vCenter       = float3_t(0.f, 1.f, 0.f);
		Dust.vSize         = float2_t(6.f, 6.f);
		Dust.vLifeTime     = float2_t(0.8f, 0.8f);
		Dust.fStartScale   = 0.6f;
		Dust.fEndScale     = 1.3f;
		Dust.fFadeInRatio  = 0.1f;
		Dust.fFadeOutRatio = 0.35f;
		Dust.iNumCols      = 8;
		Dust.iNumRows      = 7;
		Desc.Layers.push_back(Dust);

		/* 파편: 여러 인스턴스가 4x2 시트에서 각자 랜덤 한 칸을 고정으로 쓰며 사방으로 튐 */
		CEffect_Particle::PARTICLE_LAYER_DESC Fragment{};
		Fragment.strTextureTag = TEXT("Prototype_Component_Texture_Fragment");
		Fragment.iNumInstances = 20;
		Fragment.iPassIndex    = 1;
		Fragment.isLoop        = false;
		Fragment.vCenter       = float3_t(0.f, 0.5f, 0.f);
		Fragment.vRange        = float3_t(2.f, 0.3f, 2.f);
		Fragment.vSize         = float2_t(0.35f, 0.7f);
		Fragment.vLifeTime     = float2_t(0.6f, 1.1f);
		Fragment.vDirection    = float3_t(0.f, 1.f, 0.f);
		Fragment.fSpreadAngle  = 90.f;
		Fragment.vSpeed        = float2_t(5.f, 11.f);
		Fragment.vAccel        = float3_t(0.f, -12.f, 0.f);
		Fragment.vRotSpeed     = float2_t(-180.f, 180.f);
		Fragment.fEndScale     = 0.7f;
		Fragment.fFadeOutRatio = 0.35f;
		Fragment.iNumCols      = 4;
		Fragment.iNumRows      = 2;
		Fragment.isStaticFrame = true;
		Desc.Layers.push_back(Fragment);

		shared_ptr<CGameObject> pEffect;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Effect_Particle"),
			ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Effect"), &Desc, &pEffect)))
			return;

		pEffect->Get_Transform()->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&vGroundPos), 1.f));
	}

	shared_ptr<CEffect_Particle> Spawn_BossDeathAshes(const float3_t& vPos)
	{
		CEffect_Particle::PARTICLE_DESC Desc{};
		Desc.iPrototypeLevelIndex = ETOUI(LEVEL::GAMEPLAY);

		/* 굵은 재 덩어리: 몸통 전체에서 천천히 피어올라 사라짐 */
		CEffect_Particle::PARTICLE_LAYER_DESC Ash{};
		Ash.strTextureTag = TEXT("Prototype_Component_Texture_Ashes");
		Ash.iNumInstances = 40;
		Ash.iPassIndex    = 1;							/* 알파 블렌드 - 재는 발광하지 않음 */
		Ash.isLoop        = true;						/* 디졸브가 끝날 때까지 계속 방출 */
		Ash.vColor        = float4_t(0.55f, 0.55f, 0.55f, 1.f);
		Ash.vCenter       = float3_t(0.f, 2.5f, 0.f);
		Ash.vRange        = float3_t(4.f, 5.f, 3.f);	/* 보스 몸 전체 */
		Ash.vSize         = float2_t(0.4f, 0.9f);
		Ash.vLifeTime     = float2_t(1.8f, 3.2f);
		Ash.vDirection    = float3_t(0.f, 1.f, 0.f);
		Ash.fSpreadAngle  = 20.f;
		Ash.vSpeed        = float2_t(0.4f, 1.1f);		/* 천천히 상승 */
		Ash.vAccel        = float3_t(0.f, 0.3f, 0.f);	/* 위로 살짝 부양 */
		Ash.vRotSpeed     = float2_t(-40.f, 40.f);
		Ash.fWiggleAmount = 0.15f;						/* 연기처럼 좌우로 흔들림 */
		Ash.fFadeInRatio  = 0.25f;
		Ash.fFadeOutRatio = 0.5f;
		Desc.Layers.push_back(Ash);

		/* 잔 재/불티: 더 작고 많이, 두 번째 텍스처 */
		CEffect_Particle::PARTICLE_LAYER_DESC Ember{};
		Ember.strTextureTag = TEXT("Prototype_Component_Texture_Ashes_2");
		Ember.iNumInstances = 30;
		Ember.iPassIndex    = 1;
		Ember.isLoop        = true;
		Ember.vColor        = float4_t(0.7f, 0.65f, 0.6f, 1.f);
		Ember.vCenter       = float3_t(0.f, 2.5f, 0.f);
		Ember.vRange        = float3_t(4.f, 5.f, 3.f);
		Ember.vSize         = float2_t(0.15f, 0.4f);
		Ember.vLifeTime     = float2_t(1.5f, 2.8f);
		Ember.vDirection    = float3_t(0.f, 1.f, 0.f);
		Ember.fSpreadAngle  = 30.f;
		Ember.vSpeed        = float2_t(0.6f, 1.4f);
		Ember.vAccel        = float3_t(0.f, 0.4f, 0.f);
		Ember.vRotSpeed     = float2_t(-60.f, 60.f);
		Ember.fWiggleAmount = 0.2f;
		Ember.fFadeInRatio  = 0.2f;
		Ember.fFadeOutRatio = 0.5f;
		Desc.Layers.push_back(Ember);

		shared_ptr<CGameObject> pEffect;
		if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Effect_Particle"),
			ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Effect"), &Desc, &pEffect)))
			return nullptr;

		pEffect->Get_Transform()->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&vPos), 1.f));

		return dynamic_pointer_cast<CEffect_Particle>(pEffect);
	}
}
