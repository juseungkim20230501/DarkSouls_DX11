#pragma once

#include "Client_Defines.h"
#include "GameObject.h"
#include "LockOn_Target.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
class CCollision;
class CCollider;
NS_END

NS_BEGIN(Client)
class IBossState;
class CHUD_Boss_Gauge;
class CCamera_Player;
class CEffect_Particle;

class CAsylum_Demon final : public CGameObject, public ILockOnTarget
{
public:
	typedef struct tagAsylumDemonDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} ASYLUMDEMON_DESC;

	enum class ASYLUM_DEMON_STATE : uint32_t
	{
		IDLE = 0,                       // a00_0000
		WALK_FORWARD,                   // a00_0200
		WALK_BACKWARD,                  // a00_0201
		WALK_LEFT,                      // a00_0202
		WALK_RIGHT,                     // a00_0203
		RUN_FORWARD,                    // a00_0500
		TURN_LEFT_90,                   // a00_0602
		TURN_RIGHT_90,                  // a00_0603
		TURN_LEFT_180,                  // a00_0604
		TURN_RIGHT_180,                 // a00_0605
		JUMP_LAND,                      // a00_0701
		AIRBORNE,                       // a00_1500
		LAND,                           // a00_1750
		DEATH,                          // a00_2200
		COLLAPSE,                       // a00_2250
		LANDING_ATTACK_HIT,             // a00_2520
		DEATH_2,                        // a00_2521
		COLLAPSE_2,                     // a00_2522
		SWING_DOWN_RIGHT,               // a00_3000
		SWING_DOWN_LEFT,                // a00_3001
		SWING_RIGHT_TO_LEFT,            // a00_3002
		SWING_LEFT_TO_RIGHT,            // a00_3003
		SWEEP_LEFT_TO_RIGHT,            // a00_3004
		SWEEP_RIGHT_TO_LEFT,            // a00_3005
		SLAM_DOWN,                      // a00_3006
		JUMP_SWING_DOWN_ONE_HAND,       // a00_3007
		BUTT_DROP,                      // a00_3008
		PRAY,                           // a00_3009
		CHARGE_SWING_DOWN,              // a00_3010
		SWING_LEFT_TO_RIGHT_2,          // a00_3011
		SWING_DOWN_RIGHT_2,             // a00_3012
		SWING_DOWN_RIGHT_3,             // a00_3013
		JUMP_SWING_DOWN_TWO_HAND,       // a00_3014
		LOOK_UP,                        // a00_3020
		LOOK_UP_IDLE,                   // a00_3021
		LOOK_UP_TO_FRONT,               // a00_3022
		JUMP_ATTACK_IF_NOT_DESCEND,     // a00_3023
		HIT,                            // a00_3500
		AIRBORNE_2,                     // a00_9000
		APPEAR,                         // a00_9060

		END
	};

private:
	CAsylum_Demon(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	CAsylum_Demon(const CAsylum_Demon& Prototype);

public:
	~CAsylum_Demon();

public:
	uint32_t      Get_NumAnimations() const;
	uint32_t      Get_CurrentAnimIndex() const;
	const char_t* Get_AnimationName(uint32_t iAnimIndex) const;
	void          Set_AnimationIndex(uint32_t iAnimIndex);

public:
	void Set_CollisionCom(shared_ptr<CCollision> pCollision) { m_pCollisionCom = pCollision; }
	void Set_TargetTransformCom(shared_ptr<CTransform> pTransform) { m_pTargetTransformCom = pTransform; }
	void Set_Camera(shared_ptr<CCamera_Player> pCamera) { m_pCamera = pCamera; }
	void Set_HPGauge(shared_ptr<CHUD_Boss_Gauge> pHPGauge);
	void Take_Damage(f32_t fDamage);
	float3_t Get_HeadPosition() const;
	void Trigger_Appear();
	void Trigger_LookUp();
	void Show_HPGauge();

public:
	virtual float3_t Get_LockOnPosition() override;
	virtual bool_t   Is_LockOnDead() const override { return m_fHP <= 0.f; }
	virtual f32_t    Get_HPRatio() const override;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	shared_ptr<CShader>     m_pShaderCom    = { nullptr };
	shared_ptr<CModel>      m_pModelCom     = { nullptr };
	shared_ptr<CCollision>  m_pCollisionCom = { nullptr };
	shared_ptr<CCollider>	m_pAttackColliderCom = { nullptr };
	shared_ptr<CCollider>	m_pHeadColliderCom = { nullptr };
	shared_ptr<CCollider>	m_pBodyColliderCom = { nullptr };

private:
	shared_ptr<CTransform> m_pTargetTransformCom;
	shared_ptr<CHUD_Boss_Gauge> m_pHPGauge;
	shared_ptr<CCamera_Player> m_pCamera;

	friend class CState_Idle;
	friend class CState_Turn;
	friend class CState_Move;
	friend class CState_Reposition;
	friend class CState_Attack;
	friend class CState_Appear;
	friend class CState_LandingHit;
	friend class CState_LookUp;
	friend class CState_Death;

private:
	bool_t m_isMeeting      = { false };
	bool_t m_isDead         = { false };
	float  m_fAttackCooldown = {};
	f32_t  m_fAppearFallY    = { 0.f };
	bool_t m_bAttackColliderActive = { false };
	f32_t  m_fHP = { 800.f };

	bool_t m_isDissolving    = { false };	/* 사망 후 디졸브(소멸) 진행 중 */
	f32_t  m_fDissolveAmount = { 0.f };		/* 0: 온전, 1: 완전 소멸 */
	shared_ptr<CEffect_Particle> m_pDeathAshes;	/* 사망 재 이펙트. 디졸브 완료 시 방출 정지 */

	unique_ptr<IBossState> m_pCurrentState;
	unique_ptr<IBossState> m_pPendingDestroy;

public:
	void Change_State(unique_ptr<IBossState> pNewState);

private:
	void   Shake_Camera(f32_t fIntensity, f32_t fDuration);
	void   Update_Ground(f32_t fTimeDelta);
	void   Update_Collider();
	void   Compute_AppearFallY();
	void   Move_WithCollision(fvector_t vWorldDelta);
	bool_t Check_Wall(fvector_t vMoveDir, f32_t fMoveDistance);

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CAsylum_Demon> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
