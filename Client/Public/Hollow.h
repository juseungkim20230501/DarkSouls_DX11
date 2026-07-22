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
class IHollowState;
class CHUD_Monster_Gauge;
class CArrow;

class CHollow final : public CGameObject, public ILockOnTarget
{
public:
	enum class VARIANT { NORMAL, KNIFE, CLUB, BOW };

	enum class HOLLOW_STATE : uint32_t
	{
		IDLE = 0,               // a00_0000
		WALK_FORWARD,           // a00_0200
		WALK_BACKWARD,          // a00_0201
		WALK_LEFT,              // a00_0202
		WALK_RIGHT,             // a00_0203
		RUN_FORWARD,            // a00_0500
		TURN_LEFT_90,           // a00_0602
		TURN_RIGHT_90,          // a00_0603
		TURN_LEFT_180,          // a00_0604
		TURN_RIGHT_180,         // a00_0605
		BACKSTEP,               // a00_0701
		SIDESTEP_LEFT,          // a00_0702
		SIDESTEP_RIGHT,         // a00_0703
		FALLING_STAND,          // a00_1500 서서 추락중
		FALLING_KNOCKED,        // a00_1510 넘어져서 추락중
		FALLING_PRONE,          // a00_1520 엎어져서 추락중
		FALLING_KNOCKED_2,      // a00_1521 넘어져서 추락중 2
		FALL_KNOCKED,           // a00_1610 넘어져서 추락
		FALL_PRONE,             // a00_1620 엎어져서 추락
		FALL_KNOCKED_2,         // a00_1621 넘어져서 추락 2
		LANDING,                // a00_1750 착지 중
		LANDING_HARD,           // a00_1751 착지 상
		GETUP_KNOCKED,          // a00_1760 넘어진 상태에서 일어남
		GETUP_PRONE,            // a00_1770 엎어진 상태에서 일어남
		GETUP_KNOCKED_2,        // a00_1771 넘어진 상태에서 일어남 2
		HIT,                    // a00_2000
		HIT_2,                  // a00_2001
		HIT_3,                  // a00_2002
		KNOCKBACK_FAR,          // a00_2014 뒤쪽으로 멀리 팅겨나감
		KNOCKBACK,              // a00_2020 뒤쪽으로 팅겨나감
		KNOCKDOWN_GETUP,        // a00_2040 엎어지고 일어남
		DEATH,                  // a00_2200
		DEATH_2,                // a00_2202
		DEATH_3,                // a00_2203
		DEATH_4,                // a00_2204
		DEATH_5,                // a00_2205
		BACKSTAB_HIT,           // a00_2500 뒤잡 피격
		BACKSTAB_DEATH,         // a00_2501 뒤잡중 사망
		FRONTSTAB_HIT,          // a00_2510 앞잡 피격
		FRONTSTAB_DEATH,        // a00_2511 앞잡중 사망
		ATTACK_1,               // a00_3000
		ATTACK_2,               // a00_3001
		ATTACK_3,               // a00_3002
		ATTACK_OFFBEAT,         // a00_3003 엇박 공격
		LUNGE_ATTACK_LOW,       // a00_3004 돌진 공격 하
		LUNGE_ATTACK_MID,       // a00_3005 돌진 공격 중
		LUNGE_ATTACK_HIGH,      // a00_3006 돌진 공격 상
		ATTACK_OFFBEAT_2,       // a00_3007 엇박 공격 2
		ATTACK_COMBO,           // a00_3008 연속 공격
		MOAN_KNEEL,             // a00_7001 무릎 꿇고 움
		MOAN_STAND,             // a00_7004 서서 움
		BOW_SHOOT_1,            // a02_3000 활쏘기 1
		BOW_SHOOT_2,            // a02_3001 활쏘기 2
		CAN_PARRY,				// a00_2100 패링 가능
		GUARD_RECOIL,			// a00_3500 

		END
	};

	typedef struct tagHollowDesc : public CGameObject::GAMEOBJECT_DESC
	{
		VARIANT      eVariant  = { VARIANT::NORMAL };
		float3_t     vPosition = {};
		float        fRotation = {};
		float3_t     vScale    = { 1.f, 1.f, 1.f };
		HOLLOW_STATE eMoanAnim = { HOLLOW_STATE::MOAN_KNEEL };
	} HOLLOW_DESC;

private:
	CHollow(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	CHollow(const CHollow& Prototype);
public:
	virtual ~CHollow();

public:
	uint32_t      Get_NumAnimations() const;
	uint32_t      Get_CurrentAnimIndex() const;
	const char_t* Get_AnimationName(uint32_t iAnimIndex) const;
	void          Set_AnimationIndex(uint32_t iAnimIndex);

public:
	void Set_CollisionCom(shared_ptr<CCollision> pCollision);
	void Set_TargetTransformCom(shared_ptr<CTransform> pTransform) { m_pTargetTransformCom = pTransform; }
	void Take_Damage(f32_t fDamage);
	void Trigger_Backstab();
	bool_t Can_Be_Parried();
	void Trigger_Parry();
	bool_t Is_Riposte_Ready() const { return m_bRiposteReady; }
	void Trigger_Frontstab();
	void Trigger_GuardRecoil();
	f32_t Get_GaugeShowTimer() const { return m_fGaugeShowTimer; }
	void Set_LockedOn(bool_t isLockedOn) { m_isLockedOn = isLockedOn; }
	bool_t Fire_Arrow(fvector_t vStartPos, fvector_t vTargetPos, f32_t fDamage);

public:
	virtual float3_t Get_LockOnPosition() override;
	virtual bool_t   Is_LockOnDead() const override { return m_isDead; }
	virtual f32_t    Get_HPRatio() const override;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	shared_ptr<CShader>	   m_pShaderCom = { nullptr };
	shared_ptr<CModel>     m_pModelCom  = { nullptr };
	shared_ptr<CCollision> m_pCollisionCom = { nullptr };
	shared_ptr<CCollider>  m_pBodyColliderCom = { nullptr };
	shared_ptr<CCollider>  m_pAttackColliderCom = { nullptr };
	shared_ptr<CHUD_Monster_Gauge> m_pHPGauge = { nullptr };
	uint32_t               m_iMeshMask  = { 0xFFFFFFFF };
	VARIANT                m_eVariant   = { VARIANT::NORMAL };
	vector<shared_ptr<CArrow>> m_pArrows;

private:
	shared_ptr<CTransform> m_pTargetTransformCom;

	friend class CHollowState_Idle;
	friend class CHollowState_Turn;
	friend class CHollowState_Move;
	friend class CHollowState_Attack;
	friend class CHollowState_Hit;
	friend class CHollowState_Death;
	friend class CHollowState_Moan;
	friend class CHollowState_BackstabHit;
	friend class CHollowState_Parried;
	friend class CHollowState_GuardRecoil;

private:
	bool_t m_isAggro         = { false };
	bool_t m_isDead          = { false };
	f32_t  m_fAttackCooldown = {};
	f32_t  m_fHP             = { 120.f };
	f32_t  m_fGaugeShowTimer = { 0.f };
	bool_t m_isLockedOn      = { false };
	uint32_t m_iMoanAnim     = { ETOUI(HOLLOW_STATE::MOAN_KNEEL) };
	bool_t m_bAttackColliderActive = { false };
	bool_t m_bRiposteReady   = { false };

	unique_ptr<IHollowState> m_pCurrentState;
	unique_ptr<IHollowState> m_pPendingDestroy;

public:
	void Change_State(unique_ptr<IHollowState> pNewState);

private:
	void Update_Ground(f32_t fTimeDelta);
	void Update_Collider();
	void Update_HPGauge(f32_t fTimeDelta);
	void Move_WithCollision(fvector_t vWorldDelta);

private:
	HRESULT Ready_Components();
	HRESULT Ready_HPGauge();
	HRESULT Ready_Arrows();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CHollow> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;

};

NS_END
