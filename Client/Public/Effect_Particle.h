#pragma once

#include "Effect.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Instance_Point;
NS_END

NS_BEGIN(Client)

/* desc 파라미터로 동작을 정의하는 범용 빌보드 파티클 이펙트.
   이펙트 하나 = 레이어 여러 개, 레이어마다 텍스처/버퍼/파라미터가 독립.
   파라미터로 표현이 안 되는 특수 동작은 이 클래스를 상속해 Update를 오버라이드한다. */
class CEffect_Particle : public CEffect
{
public:
	typedef struct tagParticleLayerDesc
	{
		wstring_t strTextureTag;
		uint32_t  iNumInstances = { 1 };
		uint32_t  iPassIndex = { 0 };				/* 0: 가산, 1: 알파 블렌드 */
		float4_t  vColor = { 1.f, 1.f, 1.f, 1.f };

		/* 방출 */
		bool_t    isLoop = { false };				/* true면 수명이 끝난 파티클을 재스폰 */
		float3_t  vCenter = {};						/* 스폰 영역 중심 (이펙트 로컬) */
		float3_t  vRange = {};						/* 스폰 영역 크기 */
		float2_t  vSize = { 0.1f, 0.1f };			/* 파티클 크기 min/max */
		float2_t  vLifeTime = { 1.f, 1.f };			/* 수명 min/max */

		/* 운동 */
		float3_t  vDirection = { 0.f, 1.f, 0.f };	/* 기준 진행 방향 */
		f32_t     fSpreadAngle = { 0.f };			/* 진행 방향 원뿔 퍼짐 (도) */
		float2_t  vSpeed = {};						/* 속력 min/max */
		float3_t  vAccel = {};						/* 가속도 (중력 등) */
		float2_t  vRotSpeed = {};					/* 빌보드 자전 속도 min/max (도/초) */
		f32_t     fWiggleAmount = { 0.f };			/* 좌우 흔들림 폭 */

		/* 수명 비율에 따른 변화 */
		f32_t     fStartScale = { 1.f };
		f32_t     fEndScale = { 1.f };
		f32_t     fFadeInRatio = { 0.f };			/* 수명 앞쪽 페이드인 구간 비율 (0이면 없음) */
		f32_t     fFadeOutRatio = { 0.f };			/* 수명 뒤쪽 페이드아웃 구간 비율 (0이면 없음) */

		/* 스프라이트 시트 (1x1이면 비활성) */
		uint32_t  iNumRows = { 1 };
		uint32_t  iNumCols = { 1 };
	} PARTICLE_LAYER_DESC;

	typedef struct tagParticleDesc : public CEffect::EFFECT_DESC
	{
		uint32_t                    iPrototypeLevelIndex = {};
		vector<PARTICLE_LAYER_DESC> Layers;
	} PARTICLE_DESC;

protected:
	typedef struct tagParticle
	{
		float3_t vPosition;
		float3_t vVelocity;
		f32_t    fSize;
		f32_t    fAngle;
		f32_t    fRotSpeed;
		f32_t    fPhase;
		f32_t    fMaxLife;
		f32_t    fElapsed;
	} PARTICLE;

	typedef struct tagLayer
	{
		PARTICLE_LAYER_DESC                  Desc;
		shared_ptr<CTexture>                 pTextureCom;
		shared_ptr<CVIBuffer_Instance_Point> pVIBufferCom;
		vector<PARTICLE>                     Particles;
	} LAYER;

protected:
	CEffect_Particle(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CEffect_Particle();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_Color(float4_t vColor);

protected:
	bool_t Update_Layer(LAYER& Layer, f32_t fTimeDelta);	/* 반환: 레이어가 아직 살아 있는지 */
	void   Respawn_Particle(const PARTICLE_LAYER_DESC& Desc, PARTICLE& Particle);

protected:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	vector<LAYER>       m_Layers;

public:
	static unique_ptr<CEffect_Particle> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
