#pragma once

#include "Client_Defines.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
class CNavigation;
class CCollision;
class CCollider;
NS_END

NS_BEGIN(Client)

class CLadder;
class CBonfire;
class CInventory;
class CWeapon;
class CHUD_Slot_Icon;
class CHUD_Interact;
class CHUD_Gain;
class CHUD_Gauge;
class CHUD_LockOn_Reticle;
class CMenu;
class CEquip_Window;
class CCamera_Player;
class ILockOnTarget;

class CPlayer final : public CContainerObject
{
public:
	typedef struct tagPlayerDesc : public CContainerObject::CONTAINEROBJECT_DESC
	{

	} PLAYER_DESC;

	enum class PLAYER_STATE : uint32_t
	{
		IDLE = 0,                   // a00_0000 아이들
		SHIELD_UP,                  // a00_0001 방패들기
		PARRY,                      // a00_0110 패링
		SHIELD_HIT_STAGGER,         // a00_0140 방패중 맞고 살짝 경직
		SHIELD_HIT_PUSHBACK,        // a00_0141 방패중 맞고 뒤로 살짝 밀림
		SHIELD_HIT_KNOCKBACK_ROLL,  // a00_0142 방패중 맞고 뒤로 구르면서 튕겨나감
		SHIELD_BREAK,               // a00_0160 방패 깨짐
		WALK_FORWARD,               // a00_0200 앞으로 걷기
		WALK_BACKWARD,              // a00_0201 뒤로 걷기 (락온)
		WALK_LEFT,                  // a00_0202 왼쪽으로 걷기
		WALK_RIGHT,                 // a00_0203 오른쪽으로 걷기
		WALK_FORWARD_SHIELD_UP,     // a00_0210 방패 들면서 앞으로 걷기
		JOG_FORWARD,                // a00_0500 앞으로 조깅
		JOG_BACKWARD,               // a00_0501 뒤로 조깅 (락온)
		JOG_LEFT,                   // a00_0502 왼쪽으로 조깅
		JOG_RIGHT,                  // a00_0503 오른쪽으로 조깅
		RUN_FORWARD,                // a00_0510 앞으로 뛰기
		RUN_STOP,                   // a00_0511 뛰다가 멈춤(약간 경직)
		TURN_LEFT_90,               // a00_0602 왼쪽으로 90도 회전
		TURN_RIGHT_90,              // a00_0603 오른쪽으로 90도 회전
		TURN_LEFT_180,              // a00_0604 왼쪽으로 180도 회전
		TURN_RIGHT_180,             // a00_0605 오른쪽으로 180도 회전
		BACKSTEP,                   // a00_0680 백스텝
		ROLL_FORWARD,               // a00_0700 앞구르기
		ROLL_BACKWARD,              // a00_0701 뒤구르기 (락온)
		ROLL_LEFT,                  // a00_0702 왼쪽구르기
		ROLL_RIGHT,                 // a00_0703 오른쪽구르기
		ROLL_FORWARD_HIT,           // a00_0720 앞 구르다 맞기
		ROLL_BACKWARD_HIT,          // a00_0721 뒤 구르다 맞기 (락온)
		ROLL_LEFT_HIT,              // a00_0722 왼쪽구르다 맞기
		ROLL_RIGHT_HIT,             // a00_0723 오른쪽 구르다 맞기
		JUMP_ROLL,                  // a00_0900 점프 후 구르기
		FREEFALL,                   // a00_1500 자유낙하
		LAND_LOW,                   // a00_1765 낙하 착지 (높이 하)
		LAND_MID,                   // a00_1766 낙하 착지 (높이 중)
		LAND_HIGH,                  // a00_1767 낙하 착지 (높이 상)
		HIT_LEFT,                   // a00_2000 왼쪽에서 맞기
		HIT_RIGHT,                  // a00_2001 오른쪽에서 맞기
		HIT_FRONT,                  // a00_2002 정면에서 맞기
		HIT_FRONT_2,                // a00_2003 정면에서 맞기2
		HIT_KNOCKBACK_RIGHT,        // a00_2014 오른쪽으로 팅겨나감
		HIT_KNOCKBACK_FRONT,        // a00_2017 앞쪽으로 팅겨나감
		DEATH,                      // a00_6073 사망
		LADDER_UP_1,                // a00_7011 사다리 타기 1
		LADDER_UP_2,                // a00_7012 사다리 타기 2
		LADDER_UP_END_1,            // a00_7013 사다리 다 탐 1
		LADDER_UP_END_2,            // a00_7014 사다리 다 탐 2
		LADDER_DOWN_START,          // a00_7020 사다리 내려가기 시작
		LADDER_DOWN_1,              // a00_7021 사다리 내려가기 1
		LADDER_DOWN_2,				// a00_7022 사다리 내려가기 2
		LADDER_DOWN_END_1,          // a00_7023 사다리 다 내림 1
		LADDER_IDLE_1,              // a00_7030 사다리 대기 1
		LADDER_IDLE_2,              // a00_7040 사다리 대기 2
		DOOR_OPEN_OUTWARD,          // a00_7110 오른쪽에서 왼쪽으로 문 열기(바깥 방향)
		DOOR_OPEN_HEAVY,            // a00_7120 문 열기(무거움)
		FOG_WALK,                   // a00_7410 안개 걷기
		ITEM_PICKUP,                // a00_7520 아이템 줍기
		POTION_HOLD,                // a00_7585 포션 들기?
		POTION_DRINK,               // a00_7586 포션 먹기?
		POTION_PUT_AWAY,            // a00_7587 포션 먹고 내려놓기?
		BONFIRE_IGNITE,             // a00_7698 화톳불 점화
		BONFIRE_SIT,                // a00_7700 화톳불 앉기
		BONFIRE_IDLE,               // a00_7701 화톳불 아이들
		BONFIRE_STAND,              // a00_7702 화톳불 서기
		NPC_KNIGHT_IDLE,            // a00_7805 상급기사 NPC 대기 자세
		ATTACK_1,                   // a23_3000 공격 1타
		ATTACK_2,                   // a23_3001 공격 2타
		GRAB,                       // a23_3201 잡기
		DASH_ATTACK_1,              // a23_3300 대쉬 공격 1타
		DASH_ATTACK_2,              // a23_3301 대쉬 공격 2타
		FALL_ATTACK_READY,          // a23_3800 낙하공격 준비
		FALL_ATTACK,                // a23_3801 낙하공격 중
		FALL_ATTACK_LANDING,        // a23_3820 낙하공격 후 내려오기
		HIT_KNOCKBACK_LEFT,         // a00_2015 왼쪽으로 튕겨나감
		HIT_KNOCKBACK_BACK,         // a00_2016 뒤쪽으로 튕겨나감
		LADDER_UP_START,            // a00_7010 사다리 타기 시작
		LADDER_DOWN_END_2,          // a00_7024 사다리 다 내림 2

		END
	};

private:
	CPlayer(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CPlayer();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	static bool_t Is_Loop_State(PLAYER_STATE eState);
	static bool_t Is_Interruptible_State(PLAYER_STATE eState);
	static PLAYER_STATE Get_NextState(PLAYER_STATE eState);
	static f32_t Get_CancelThreshold(PLAYER_STATE eState);
	static bool_t Is_Ladder_State(PLAYER_STATE eState);
	static bool_t Is_Bonfire_State(PLAYER_STATE eState);
	static bool_t Is_Falling_State(PLAYER_STATE eState);
	static bool_t Is_Locomotion_State(PLAYER_STATE eState);

private:
	uint32_t m_iState = {};
	bool_t m_isPrevESCDown = { false };
	bool_t m_isCursorLocked = { true };
	bool_t m_isPrevLBDown = { false };
	bool_t m_isPrevShiftDown = { false };
	bool_t m_isPrevSpaceDown = { false };
	bool_t m_isPrevRDown = { false };
	bool_t m_isPrevEDown = { false };
	bool_t m_isPrevWheelDown = { false };
	float4_t m_vLadderRefLook = {};
	float4_t m_vLadderRefRight = {};
	bool_t m_isSkipNextBlend = { false };
	shared_ptr<CLadder> m_pCurrentLadder = { nullptr };
	shared_ptr<CBonfire> m_pCurrentBonfire = { nullptr };
	shared_ptr<CCamera_Player> m_pCamera = { nullptr };
	f32_t m_fSpaceHeldTime = {};
	f32_t m_fRunRollGrace = {};
	f32_t m_fPrevFootstepProgress = { -1.f };
	uint32_t m_iPrevFootstepState = { static_cast<uint32_t>(-1) };
	bool_t m_bRiposteSoundActive = { false };
	f32_t m_fPrevRiposteProgress = { -1.f };
	uint32_t m_iRiposteSoundMask = { 0 };
	uint32_t m_iPrevAttackState = { static_cast<uint32_t>(-1) };
	bool_t m_bAttackSwingPlayed = { false };
	uint32_t m_iPrevLadderStepState = { static_cast<uint32_t>(-1) };

private:
	shared_ptr<CNavigation> m_pNavigationCom = { nullptr };
	shared_ptr<CCollision> m_pCollisionCom = { nullptr };
	shared_ptr<CCollider> m_pColliderCom = { nullptr };
	shared_ptr<CCollider> m_pFallAttackColliderCom = { nullptr };
	shared_ptr<CCollider> m_pGuardColliderCom = { nullptr };

	f32_t m_fFallSpeed = {};
	f32_t m_fFallStartHeight = {};
	float3_t m_vFallHorizontalVelocity = {};

	f32_t m_fHP = { 500.f };
	f32_t m_fMaxHP = { 500.f };
	f32_t m_fAtk = { 50.f };
	bool_t m_bAttackHasHit = { false };

	shared_ptr<ILockOnTarget> m_pLockOnTarget = { nullptr };
	float4_t m_vLockOnPoint = {};
	bool_t m_isAligningToCamera = { false };

	shared_ptr<CHUD_LockOn_Reticle> m_pLockOnReticle = { nullptr };

	shared_ptr<CInventory> m_pInventory = { nullptr };
	ITEM_ID m_eEquippedWeaponID = { ITEM_ID::STRAIGHT_SWORD_HILT };
	bool_t m_bShieldEquipped = { false };
	bool_t m_bEstusUnlocked = { false };

	shared_ptr<CHUD_Slot_Icon> m_pWeaponSlotIcon = { nullptr };
	shared_ptr<CHUD_Slot_Icon> m_pShieldSlotIcon = { nullptr };
	shared_ptr<CHUD_Slot_Icon> m_pPotionSlotIcon = { nullptr };
	shared_ptr<CHUD_Slot_Icon> m_pEquipWindowWeaponIcon = { nullptr };
	shared_ptr<CHUD_Slot_Icon> m_pEquipWindowShieldIcon = { nullptr };
	shared_ptr<CMenu> m_pMenuObject = { nullptr };
	shared_ptr<CHUD_Interact> m_pInteractHUD = { nullptr };
	shared_ptr<CHUD_Gain> m_pGainHUD = { nullptr };
	shared_ptr<CHUD_Gauge> m_pHPGauge = { nullptr };
	shared_ptr<CEquip_Window> m_pEquipWindowObject = { nullptr };

#ifdef _DEBUG
	vector_t m_vSavePos = {};
#endif // _DEBUG


private:
	void Update_State(f32_t fTimeDelta);
	void Update_LockOn(f32_t fTimeDelta);
	void Try_LockOn();
	void Set_LockOnTarget(shared_ptr<ILockOnTarget> pTarget);
	void Face_LockOnTarget(f32_t fTimeDelta);
	f32_t Steer_Facing(fvector_t vTargetLook, f32_t fTimeDelta);
	void Update_LadderTransitions(bool_t isStillPlaying);
	void Update_BonfireTransitions(bool_t isStillPlaying, bool_t isEPressed, bool_t bHasMovInput);
	void Update_Freefall(f32_t fTimeDelta);
	void Update_Walk(f32_t fTimeDelta);
	void Update_Footstep();
	void Update_RiposteSound();
	void Update_LadderSound();
	void Play_LandSound();
	void Update_Ladder(f32_t fTimeDelta);
	void Update_Menu();
	bool_t Is_Guarding() const;
	void Refresh_PotionSlot();

private:
	HRESULT Ready_PartObjects();
	HRESULT Ready_Components();

public:
	const float4_t* Get_LockOnPointPtr() const { return &m_vLockOnPoint; }
	void Set_LockOnReticle(shared_ptr<CHUD_LockOn_Reticle> pLockOnReticle) { m_pLockOnReticle = pLockOnReticle; }
	void Set_Camera(shared_ptr<CCamera_Player> pCamera) { m_pCamera = pCamera; }
	CInventory* Get_Inventory() const { return m_pInventory.get(); }
	void Equip_Weapon(ITEM_ID eWeaponID);
	void Equip_Shield();
	ITEM_ID Get_EquippedWeaponID() const { return m_eEquippedWeaponID; }
	ITEM_ID Get_EquippedShieldID() const { return m_bShieldEquipped ? ITEM_ID::SPIDER_SHIELD : ITEM_ID::END; }
	ITEM_ID Get_EquippedPotionID() const;
	void Set_EquipIcons(shared_ptr<CHUD_Slot_Icon> pWeaponIcon, shared_ptr<CHUD_Slot_Icon> pShieldIcon, shared_ptr<CHUD_Slot_Icon> pPotionIcon);
	void Set_EquipWindowIcons(shared_ptr<CHUD_Slot_Icon> pWeaponIcon, shared_ptr<CHUD_Slot_Icon> pShieldIcon);
	void Set_MenuObject(shared_ptr<CMenu> pMenuObject) { m_pMenuObject = pMenuObject; }
	void Set_InteractHUD(shared_ptr<CHUD_Interact> pInteractHUD) { m_pInteractHUD = pInteractHUD; }
	void Set_GainHUD(shared_ptr<CHUD_Gain> pGainHUD) { m_pGainHUD = pGainHUD; }
	void Set_HPGauge(shared_ptr<CHUD_Gauge> pHPGauge);
	void Show_ItemGain(ITEM_ID eItemID, int32_t iCount);
	void Set_EquipWindowObject(shared_ptr<CEquip_Window> pEquipWindowObject) { m_pEquipWindowObject = pEquipWindowObject; }
	void Open_WeaponSelection();
	void Open_ShieldSelection();
	void Set_CollisionCom(shared_ptr<CCollision> pCollision) { m_pCollisionCom = pCollision; }
	void Take_Damage(f32_t fDamage, CGameObject* pAttacker, float3_t vHitPos);
	void Spawn_GuardSpark(const float3_t& vHitPos);
	bool_t Is_FallAttacking() const { return ETOUI(PLAYER_STATE::FALL_ATTACK) == m_iState || ETOUI(PLAYER_STATE::FALL_ATTACK_READY) == m_iState; }
	
	void Enter_Ladder(shared_ptr<CLadder> pLadder);
	void Enter_Bonfire(shared_ptr<CBonfire> pBonfire);
	void Enter_ItemPickup();

	template <typename T>
	void Enter_Gate(shared_ptr<T> pGate, PLAYER_STATE eOpenState)
	{
		if (pGate->Is_Opening())
			return;

		pGate->Open();
		m_iState = ETOUI(eOpenState);
	}

public:
	static unique_ptr<CPlayer> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
