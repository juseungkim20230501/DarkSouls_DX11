#include "Player.h"

#include "Body_Player.h"
#include "Head_Player.h"
#include "Arm_Player.h"
#include "Leg_Player.h"

#include "Weapon.h"
#include "Shield.h"
#include "Ladder.h"
#include "Bonfire.h"
#include "Inventory.h"
#include "HUD_Slot_Icon.h"
#include "HUD_Interact.h"
#include "HUD_Gain.h"
#include "HUD_Gauge.h"
#include "HUD_LockOn_Reticle.h"
#include "Equip_Window.h"
#include "Menu.h"
#include "Interactable.h"
#include "LockOn_Target.h"
#include "Item.h"
#include "Asylum_Demon.h"
#include "Arrow.h"
#include "Effect_Particle.h"
#include "Hollow.h"
#include "Camera_Player.h"

namespace
{
	struct PLAYER_STATE_DATA
	{
		bool_t                 isLoop           = true;
		bool_t                 isInterruptible  = false;
		f32_t                  fCancelThreshold = 0.5f;
		CPlayer::PLAYER_STATE  eNextState       = CPlayer::PLAYER_STATE::IDLE;
	};

	typedef struct tagPlayerStateEntry
	{
		CPlayer::PLAYER_STATE eState;
		PLAYER_STATE_DATA     tData;
	} PLAYER_STATE_ENTRY;

	constexpr PLAYER_STATE_ENTRY g_PlayerStateTable[] = {
		{ CPlayer::PLAYER_STATE::ATTACK_1,        { false, false, 0.22f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::ATTACK_2,        { false, false, 0.22f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::GRAB,            { false, false, 1.f,   CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::SHIELD_UP,       { false, true,  0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::SHIELD_HIT_STAGGER, { false, false, 0.5f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::PARRY,           { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::BACKSTEP,        { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::RUN_STOP,        { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::ROLL_FORWARD,    { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::ROLL_BACKWARD,   { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::ROLL_LEFT,       { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::ROLL_RIGHT,      { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::JUMP_ROLL,       { false, false, 1.f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::LAND_LOW,        { false, false, 1.f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::LAND_MID,        { false, false, 1.f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::LAND_HIGH,       { false, false, 1.f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::FALL_ATTACK_READY, { false, false, 1.f, CPlayer::PLAYER_STATE::FALL_ATTACK } },
		{ CPlayer::PLAYER_STATE::FALL_ATTACK,       { false, false, 0.1f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::FALL_ATTACK_LANDING, { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::HIT_KNOCKBACK_FRONT, { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::HIT_KNOCKBACK_BACK,  { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::HIT_KNOCKBACK_LEFT,  { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::HIT_KNOCKBACK_RIGHT, { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::HIT_LEFT,        { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::HIT_RIGHT,       { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::HIT_FRONT,       { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::HIT_FRONT_2,     { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::POTION_HOLD,     { false, false, 1.f,   CPlayer::PLAYER_STATE::POTION_DRINK } },
		{ CPlayer::PLAYER_STATE::POTION_DRINK,    { false, false, 1.f,   CPlayer::PLAYER_STATE::POTION_PUT_AWAY } },
		{ CPlayer::PLAYER_STATE::POTION_PUT_AWAY, { false, false, 1.f,   CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::LADDER_DOWN_START, { false, false, 1.f, CPlayer::PLAYER_STATE::LADDER_DOWN_1 } },
		{ CPlayer::PLAYER_STATE::LADDER_DOWN_1,     { false, false, 1.f, CPlayer::PLAYER_STATE::LADDER_DOWN_2 } },
		{ CPlayer::PLAYER_STATE::LADDER_DOWN_2,     { false, false, 1.f, CPlayer::PLAYER_STATE::LADDER_DOWN_1 } },
		{ CPlayer::PLAYER_STATE::LADDER_IDLE_1,     { false, false, 1.f, CPlayer::PLAYER_STATE::LADDER_IDLE_2 } },
		{ CPlayer::PLAYER_STATE::LADDER_IDLE_2,     { false, false, 1.f, CPlayer::PLAYER_STATE::LADDER_IDLE_1 } },
		{ CPlayer::PLAYER_STATE::LADDER_UP_1,       { false, false, 1.f, CPlayer::PLAYER_STATE::LADDER_UP_2 } },
		{ CPlayer::PLAYER_STATE::LADDER_UP_2,       { false, false, 1.f, CPlayer::PLAYER_STATE::LADDER_UP_1 } },
		{ CPlayer::PLAYER_STATE::LADDER_DOWN_END_1, { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::LADDER_DOWN_END_2, { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::LADDER_UP_END_1,   { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::LADDER_UP_END_2,   { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::LADDER_UP_START,   { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::BONFIRE_IGNITE,    { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::BONFIRE_SIT,       { false, false, 1.f, CPlayer::PLAYER_STATE::BONFIRE_IDLE } },
		{ CPlayer::PLAYER_STATE::BONFIRE_IDLE,      { true,  false, 1.f, CPlayer::PLAYER_STATE::BONFIRE_IDLE } },
		{ CPlayer::PLAYER_STATE::BONFIRE_STAND,     { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::DOOR_OPEN_OUTWARD, { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::DOOR_OPEN_HEAVY, { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::ITEM_PICKUP,      { false, false, 1.f, CPlayer::PLAYER_STATE::IDLE } },
	};

	const PLAYER_STATE_DATA& Get_PlayerStateData(CPlayer::PLAYER_STATE eState)
	{
		static constexpr PLAYER_STATE_DATA DefaultData{};

		for (const auto& Entry : g_PlayerStateTable)
		{
			if (Entry.eState == eState)
				return Entry.tData;
		}

		return DefaultData;
	}

	typedef struct tagPlayerAttackDef
	{
		CPlayer::PLAYER_STATE eState;
		f32_t                 fHitStart;
		f32_t                 fHitEnd;
		f32_t                 fDamage;
	} PLAYER_ATTACK;

	constexpr PLAYER_ATTACK g_PlayerAttacks[] = {
		{ CPlayer::PLAYER_STATE::ATTACK_1, 0.1f, 0.3f, 1.f },
		{ CPlayer::PLAYER_STATE::ATTACK_2, 0.1f, 0.3f, 1.1f },
		{ CPlayer::PLAYER_STATE::FALL_ATTACK, 0.1f, 1.f, 2.f },
		{ CPlayer::PLAYER_STATE::FALL_ATTACK_READY, 0.f, 1.f, 2.f },
	};

	const PLAYER_ATTACK* Find_PlayerAttack(CPlayer::PLAYER_STATE eState)
	{
		for (const auto& atk : g_PlayerAttacks)
		{
			if (atk.eState == eState)
				return &atk;
		}

		return nullptr;
	}

	template <typename T>
	shared_ptr<T> Find_Nearby(const shared_ptr<CTransform>& pSelfTransformCom, const tchar_t* pLayerTag = TEXT("Layer_Object"))
	{
		shared_ptr<T> pNearest = nullptr;
		f32_t fNearestDist = {};

		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), pLayerTag))
		{
			auto pTarget = dynamic_pointer_cast<T>(pObj);

			if (!pTarget)
				continue;

			vector_t vDiff = pObj->Get_Transform()->Get_State(STATE::POSITION) - pSelfTransformCom->Get_State(STATE::POSITION);
			f32_t fDist = XMVectorGetX(XMVector3Length(vDiff));

			if (fDist > pTarget->Get_InteractRange())
				continue;

			if (!pNearest || fDist < fNearestDist)
			{
				pNearest = pTarget;
				fNearestDist = fDist;
			}
		}

		return pNearest;
	}

	constexpr f32_t fBackstabRange        = 1.8f;
	constexpr f32_t fBackstabDotThreshold = 0.97f;

	shared_ptr<CHollow> Find_BackstabTarget(const shared_ptr<CTransform>& pSelfTransformCom)
	{
		vector_t vPlayerLook = XMVector3Normalize(XMVectorSetY(pSelfTransformCom->Get_State(STATE::LOOK), 0.f));

		shared_ptr<CHollow> pNearest = nullptr;
		f32_t fNearestDist = {};

		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Monster")))
		{
			auto pHollow = dynamic_pointer_cast<CHollow>(pObj);

			if (!pHollow || pHollow->Is_LockOnDead())
				continue;

			f32_t fDist = pSelfTransformCom->Compute_DistanceToTarget(pHollow->Get_Transform());

			if (fDist > fBackstabRange)
				continue;

			vector_t vHollowLook = XMVector3Normalize(XMVectorSetY(pHollow->Get_Transform()->Get_State(STATE::LOOK), 0.f));

			if (XMVectorGetX(XMVector3Dot(vPlayerLook, vHollowLook)) < fBackstabDotThreshold)
				continue;

			if (!pNearest || fDist < fNearestDist)
			{
				pNearest = pHollow;
				fNearestDist = fDist;
			}
		}

		return pNearest;
	}

	constexpr f32_t fParryRange        = 2.2f;
	constexpr f32_t fParryWindowStart  = 0.05f;
	constexpr f32_t fParryWindowEnd    = 0.5f;
	constexpr f32_t fParryFrontDotThreshold = 0.3f;

	constexpr f32_t fFrontstabRange        = 1.8f;
	constexpr f32_t fFrontstabDotThreshold = -0.5f;

	shared_ptr<CHollow> Find_ParryTarget(const shared_ptr<CTransform>& pSelfTransformCom)
	{
		vector_t vPlayerLook = XMVector3Normalize(XMVectorSetY(pSelfTransformCom->Get_State(STATE::LOOK), 0.f));

		shared_ptr<CHollow> pNearest = nullptr;
		f32_t fNearestDist = {};

		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Monster")))
		{
			auto pHollow = dynamic_pointer_cast<CHollow>(pObj);

			if (!pHollow || !pHollow->Can_Be_Parried())
				continue;

			f32_t fDist = pSelfTransformCom->Compute_DistanceToTarget(pHollow->Get_Transform());

			if (fDist > fParryRange)
				continue;

			vector_t vToHollow = XMVector3Normalize(XMVectorSetY(
				pHollow->Get_Transform()->Get_State(STATE::POSITION) - pSelfTransformCom->Get_State(STATE::POSITION), 0.f));

			if (XMVectorGetX(XMVector3Dot(vPlayerLook, vToHollow)) < fParryFrontDotThreshold)
				continue;

			if (!pNearest || fDist < fNearestDist)
			{
				pNearest = pHollow;
				fNearestDist = fDist;
			}
		}

		return pNearest;
	}

	shared_ptr<CHollow> Find_FrontstabTarget(const shared_ptr<CTransform>& pSelfTransformCom)
	{
		vector_t vPlayerLook = XMVector3Normalize(XMVectorSetY(pSelfTransformCom->Get_State(STATE::LOOK), 0.f));

		shared_ptr<CHollow> pNearest = nullptr;
		f32_t fNearestDist = {};

		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Monster")))
		{
			auto pHollow = dynamic_pointer_cast<CHollow>(pObj);

			if (!pHollow || pHollow->Is_LockOnDead() || !pHollow->Is_Riposte_Ready())
				continue;

			f32_t fDist = pSelfTransformCom->Compute_DistanceToTarget(pHollow->Get_Transform());

			if (fDist > fFrontstabRange)
				continue;

			vector_t vHollowLook = XMVector3Normalize(XMVectorSetY(pHollow->Get_Transform()->Get_State(STATE::LOOK), 0.f));

			if (XMVectorGetX(XMVector3Dot(vPlayerLook, vHollowLook)) > fFrontstabDotThreshold)
				continue;

			if (!pNearest || fDist < fNearestDist)
			{
				pNearest = pHollow;
				fNearestDist = fDist;
			}
		}

		return pNearest;
	}

	shared_ptr<CHollow> Find_RecentlyDamagedHollow()
	{
		shared_ptr<CHollow> pBest = nullptr;
		f32_t fBestTimer = 0.f;

		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Monster")))
		{
			auto pHollow = dynamic_pointer_cast<CHollow>(pObj);

			if (!pHollow || pHollow->Get_GaugeShowTimer() <= fBestTimer)
				continue;

			pBest = pHollow;
			fBestTimer = pHollow->Get_GaugeShowTimer();
		}

		return pBest;
	}
}

CPlayer::CPlayer(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CPlayer::~CPlayer()
{
}

HRESULT CPlayer::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CPlayer::Initialize(void* pArg)
{
	CContainerObject::CONTAINEROBJECT_DESC		Desc{};
	Desc.fSpeedPerSec = 10.f;
	Desc.fRotationPerSec = 180.f;

	if (FAILED(__super::Initialize(&Desc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (FAILED(Ready_PartObjects()))
		return E_FAIL;

	m_pInventory = CInventory::Create();
	m_pInventory->Add_Item(m_eEquippedWeaponID);

	/* Player Starting POS */
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(15.8f, -15.2f, 47.f, 1.f));
	m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), 200.f);

	/* 레벨 시작 시 앉는 동작(BONFIRE_SIT) 없이 이미 앉은 상태(BONFIRE_IDLE)로 시작 */
	m_iState = ETOUI(PLAYER_STATE::BONFIRE_IDLE);

	return S_OK;
}

void CPlayer::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

	CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
}

void CPlayer::Update(f32_t fTimeDelta)
{
	Update_Menu();

#ifdef _DEBUG
	if (CGameInstance::Get().Get_DIKeyState(DIK_1))
	{
		m_vSavePos = m_pTransformCom->Get_State(STATE::POSITION);
	}

	if (CGameInstance::Get().Get_DIKeyState(DIK_2))
	{
		m_pTransformCom->Set_State(STATE::POSITION, m_vSavePos);
	}
#endif

	if (m_isCursorLocked)
	{
		Update_LockOn(fTimeDelta);
		Update_State(fTimeDelta);
	}

	__super::Update(fTimeDelta);

	if (m_isSkipNextBlend)
	{
		const wchar_t* pPartTags[] = { TEXT("Part_Body"), TEXT("Part_Head"), TEXT("Part_Arm"), TEXT("Part_Leg") };
		for (const auto* pPartTag : pPartTags)
		{
			auto pModel = static_pointer_cast<CModel>(CGameInstance::Get().Get_Component(
				ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player"), pPartTag, TEXT("Com_Model"), 0));

			if (pModel)
				pModel->Skip_Blend();
		}

		m_isSkipNextBlend = false;
	}

	Update_Footstep();
	Update_RiposteSound();
	Update_LadderSound();

	/* 앞/뒤잡 처형(GRAB) 중엔 시네마틱 카메라 */
	if (m_pCamera && ETOUI(PLAYER_STATE::GRAB) == m_iState)
		m_pCamera->Set_ExecutionCam();

	if (const PLAYER_ATTACK* pAtk = Find_PlayerAttack(static_cast<PLAYER_STATE>(m_iState)))
	{
		auto pArmModel = static_pointer_cast<CModel>(CGameInstance::Get().Get_Component(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player"), TEXT("Part_Arm"), TEXT("Com_Model"), 0));

		f32_t fProgress = pArmModel->Get_CurrentAnimProgress();

		/* 새 공격(콤보 포함) 진입 시 스윙 사운드 플래그 리셋 */
		if (m_iState != m_iPrevAttackState)
		{
			m_iPrevAttackState = m_iState;
			m_bAttackSwingPlayed = false;
		}

		/* 검 휘두르는 소리 (swing-sword/2 랜덤, 타격 시작 지점에 1회) */
		if (!m_bAttackSwingPlayed && fProgress >= pAtk->fHitStart)
		{
			m_bAttackSwingPlayed = true;
			CGameInstance::Get().Play_Sound(
				CGameInstance::Get().Random() < 0.5f ? TEXT("SE_swing-sword") : TEXT("SE_swing-sword2"), 0.6f);
		}

		if (!m_bAttackHasHit && fProgress >= pAtk->fHitStart && fProgress <= pAtk->fHitEnd)
		{
			bool_t isFallAttacking = ETOUI(PLAYER_STATE::FALL_ATTACK) == m_iState || ETOUI(PLAYER_STATE::FALL_ATTACK_READY) == m_iState;

			shared_ptr<CCollider> pHitCollider = isFallAttacking
				? m_pFallAttackColliderCom
				: static_pointer_cast<CCollider>(CGameInstance::Get().Get_Component(
					ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player"), TEXT("Part_Weapon"), TEXT("Com_Collider_Sphere"), 0));

			CGameInstance::Get().Add_HitBox(pHitCollider, this, ETOI(TEAM::PLAYER), pAtk->fDamage * m_fAtk,
				[this](CGameObject* pTarget)
				{
					m_bAttackHasHit = true;

					/* 적 살을 베는 소리 (hit_iron-cut-meat/2 랜덤) */
					CGameInstance::Get().Play_Sound(
						CGameInstance::Get().Random() < 0.5f ? TEXT("SE_hit_iron-cut-meat") : TEXT("SE_hit_iron-cut-meat2"), 0.7f);

					if (ETOUI(PLAYER_STATE::FALL_ATTACK) == m_iState || ETOUI(PLAYER_STATE::FALL_ATTACK_READY) == m_iState)
					{
						if (auto pBoss = dynamic_cast<CAsylum_Demon*>(pTarget))
						{
							constexpr f32_t fHeadTopOffset = 0.8f;

							float3_t vHeadPos = pBoss->Get_HeadPosition();
							m_pTransformCom->Set_State(STATE::POSITION,
								XMVectorSet(vHeadPos.x, vHeadPos.y, vHeadPos.z + fHeadTopOffset, 1.f));
						}

						m_iState = ETOUI(PLAYER_STATE::FALL_ATTACK_LANDING);
					}
				});
		}
	}
	else
		m_iPrevAttackState = static_cast<uint32_t>(-1);

	if (ETOUI(PLAYER_STATE::PARRY) == m_iState)
	{
		auto pArmModel = static_pointer_cast<CModel>(CGameInstance::Get().Get_Component(
			ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player"), TEXT("Part_Arm"), TEXT("Com_Model"), 0));

		f32_t fProgress = pArmModel->Get_CurrentAnimProgress();

		if (fProgress >= fParryWindowStart && fProgress <= fParryWindowEnd)
		{
			if (auto pParryTarget = Find_ParryTarget(m_pTransformCom))
			{
				pParryTarget->Trigger_Parry();
				CGameInstance::Get().Play_Sound(TEXT("SE_kill-success"), 0.8f);   /* 패리 성공 신호 */
			}
		}
	}

	if (m_isCursorLocked)
	{
		if (Is_Falling_State(static_cast<PLAYER_STATE>(m_iState)))
			Update_Freefall(fTimeDelta);
		else if (Is_Ladder_State(static_cast<PLAYER_STATE>(m_iState)))
			Update_Ladder(fTimeDelta);
		else
			Update_Walk(fTimeDelta);
	}

	m_pColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
	m_pFallAttackColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
	m_pGuardColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));

	if (Is_Guarding())
	{
		CGameInstance::Get().Add_HurtBox(m_pGuardColliderCom, this, ETOI(TEAM::PLAYER),
			[this](f32_t fDamage, CGameObject* pAttacker, float3_t vHitPos)
			{
				if (auto pHollow = dynamic_cast<CHollow*>(pAttacker))
				{
					pHollow->Trigger_GuardRecoil();
					m_iState = ETOUI(PLAYER_STATE::SHIELD_HIT_STAGGER);
					Spawn_GuardSpark(vHitPos);
				}
				else
					Take_Damage(fDamage, pAttacker, vHitPos);
			});
	}

	/* 처형(앞잡/뒤잡, GRAB) 중엔 무적 - 몸통 hurtbox를 등록하지 않는다 */
	if (ETOUI(PLAYER_STATE::GRAB) != m_iState)
	{
		CGameInstance::Get().Add_HurtBox(m_pColliderCom, this, ETOI(TEAM::PLAYER),
			[this](f32_t fDamage, CGameObject* pAttacker, float3_t vHitPos) { Take_Damage(fDamage, pAttacker, vHitPos); });
	}
}

bool_t CPlayer::Is_Guarding() const
{
	bool_t isRBDown = 0 != (CGameInstance::Get().Get_DIMouseState(DIM::RB) & 0x80);

	return m_bShieldEquipped && isRBDown &&
		(ETOUI(PLAYER_STATE::SHIELD_UP) == m_iState || ETOUI(PLAYER_STATE::SHIELD_HIT_STAGGER) == m_iState ||
			Is_Locomotion_State(static_cast<PLAYER_STATE>(m_iState)));
}

void CPlayer::Take_Damage(f32_t fDamage, CGameObject* pAttacker, float3_t vHitPos)
{
	if (auto pHollow = dynamic_cast<CHollow*>(pAttacker))
	{
		vector_t vToHit = XMVectorSetY(XMVectorSubtract(XMLoadFloat3(&vHitPos), m_pTransformCom->Get_State(STATE::POSITION)), 0.f);

		if (Is_Guarding() && XMVectorGetX(XMVector3Dot(vToHit, m_pTransformCom->Get_State(STATE::LOOK))) > 0.f)
		{
			pHollow->Trigger_GuardRecoil();
			m_iState = ETOUI(PLAYER_STATE::SHIELD_HIT_STAGGER);
			Spawn_GuardSpark(vHitPos);
			return;
		}
	}
	else if (dynamic_cast<CArrow*>(pAttacker))
	{
		vector_t vToHit = XMVectorSetY(XMVectorSubtract(XMLoadFloat3(&vHitPos), m_pTransformCom->Get_State(STATE::POSITION)), 0.f);

		/* 화살은 튕겨낼 대상이 없으니 상태·스파크만. 화살 소멸은 화살 쪽 HitBox 콜백이 처리. */
		if (Is_Guarding() && XMVectorGetX(XMVector3Dot(vToHit, m_pTransformCom->Get_State(STATE::LOOK))) > 0.f)
		{
			m_iState = ETOUI(PLAYER_STATE::SHIELD_HIT_STAGGER);
			Spawn_GuardSpark(vHitPos);
			return;
		}
	}

	m_fHP = max(0.f, m_fHP - fDamage);

	if (m_pHPGauge)
		m_pHPGauge->Set_FillRatio(m_fHP / m_fMaxHP);

	bool_t bBoss   = nullptr != dynamic_cast<CAsylum_Demon*>(pAttacker);
	bool_t bHollow = nullptr != dynamic_cast<CHollow*>(pAttacker);
	bool_t bArrow  = nullptr != dynamic_cast<CArrow*>(pAttacker);

	if (bBoss || bHollow || bArrow)
	{
		vector_t vToHit = XMVectorSetY(XMVectorSubtract(XMLoadFloat3(&vHitPos), m_pTransformCom->Get_State(STATE::POSITION)), 0.f);

		f32_t fForward = XMVectorGetX(XMVector3Dot(vToHit, m_pTransformCom->Get_State(STATE::LOOK)));
		f32_t fRight   = XMVectorGetX(XMVector3Dot(vToHit, m_pTransformCom->Get_State(STATE::RIGHT)));

		if (bBoss)
		{
			/* boss hits knock the player back */
			if (fabsf(fForward) >= fabsf(fRight))
				m_iState = ETOUI(0.f <= fForward ? PLAYER_STATE::HIT_KNOCKBACK_FRONT : PLAYER_STATE::HIT_KNOCKBACK_BACK);
			else
				m_iState = ETOUI(0.f <= fRight ? PLAYER_STATE::HIT_KNOCKBACK_LEFT : PLAYER_STATE::HIT_KNOCKBACK_RIGHT);

			/* 넉백 피격 신음 (player_m_voice-m-damage-m-1~3 랜덤, 본인 목소리 2D) */
			tchar_t szTag[48] = {};
			swprintf_s(szTag, TEXT("SE_player_damage%d"), 1 + rand() % 3);
			CGameInstance::Get().Play_Sound(szTag, 0.8f);
		}
		else
		{
			/* hollow / arrow hits play a directional flinch (no back anim - fall back to front) */
			if (fabsf(fRight) > fabsf(fForward))
				m_iState = ETOUI(0.f <= fRight ? PLAYER_STATE::HIT_RIGHT : PLAYER_STATE::HIT_LEFT);
			else
				m_iState = ETOUI(rand() % 2 ? PLAYER_STATE::HIT_FRONT : PLAYER_STATE::HIT_FRONT_2);

			/* 갑옷 피격음 (hit_iron-cut-iron 1~3 랜덤, 2D) */
			tchar_t szTag[48] = {};
			swprintf_s(szTag, TEXT("SE_player_ironhit%d"), 1 + rand() % 3);
			CGameInstance::Get().Play_Sound(szTag, 0.7f);
		}
	}

#ifdef _DEBUG
	wchar_t buf[128];
	swprintf_s(buf, L"[PLAYER] HIT | DAMAGE=%.1f | HP=%.1f\n", fDamage, m_fHP);
	OutputDebugStringW(buf);
#endif
}

void CPlayer::Spawn_GuardSpark(const float3_t& vHitPos)
{
	/* 방패로 막아 스파크 튈 때의 소리 (spark/sparkx/sparkxx 랜덤) */
	const tchar_t* pSparkTags[] = { TEXT("SE_spark"), TEXT("SE_sparkx"), TEXT("SE_sparkxx") };
	CGameInstance::Get().Play_Sound(pSparkTags[rand() % 3], 0.6f);

	CEffect_Particle::PARTICLE_DESC Desc{};
	Desc.iPrototypeLevelIndex = ETOUI(LEVEL::GAMEPLAY);

	CEffect_Particle::PARTICLE_LAYER_DESC Layer{};
	Layer.strTextureTag = TEXT("Prototype_Component_Texture_Spark");
	Layer.iNumInstances = 1;
	Layer.iPassIndex    = 0;						
	Layer.isLoop        = false;					
	Layer.vSize         = float2_t(0.4f, 0.4f);
	Layer.vLifeTime     = float2_t(0.25f, 0.25f);	
	Layer.iNumCols      = 5;
	Layer.iNumRows      = 1;
	Desc.Layers.push_back(Layer);

	CEffect_Particle::PARTICLE_LAYER_DESC Debris{};
	Debris.strTextureTag = TEXT("Prototype_Component_Texture_Spark_2");
	Debris.iNumInstances = 25;
	Debris.iPassIndex    = 0;						
	Debris.isLoop        = false;					
	Debris.vSize         = float2_t(0.01f, 0.03f);
	Debris.vLifeTime     = float2_t(0.4f, 0.7f);

	vector_t vBurstDir = XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK)) + XMVectorSet(0.f, 0.4f, 0.f, 0.f);
	XMStoreFloat3(&Debris.vDirection, vBurstDir);
	Debris.fSpreadAngle  = 70.f;
	Debris.vSpeed        = float2_t(1.5f, 3.f);
	Debris.vAccel        = float3_t(0.f, -4.f, 0.f);
	Debris.fFadeOutRatio = 0.4f;
	Desc.Layers.push_back(Debris);

	shared_ptr<CGameObject> pEffect;
	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Effect_Particle"),
		ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Effect"), &Desc, &pEffect)))
		return;

	pEffect->Get_Transform()->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&vHitPos), 1.f));
}

void CPlayer::Update_LockOn(f32_t fTimeDelta)
{
	constexpr f32_t fLockOnBreakRange = 25.f;

	bool_t isWheelDown = 0 != (CGameInstance::Get().Get_DIMouseState(DIM::WHEEL) & 0x80);
	bool_t isWheelPressed = isWheelDown && false == m_isPrevWheelDown;
	m_isPrevWheelDown = isWheelDown;

	if (isWheelPressed)
	{
		if (m_pLockOnTarget)
			Set_LockOnTarget(nullptr);
		else
			Try_LockOn();
	}

	if (m_pLockOnTarget)
	{
		float3_t vPoint = m_pLockOnTarget->Get_LockOnPosition();
		vector_t vToPoint = XMLoadFloat3(&vPoint) - m_pTransformCom->Get_State(STATE::POSITION);

		if (m_pLockOnTarget->Is_LockOnDead() ||
			XMVectorGetX(XMVector3Length(vToPoint)) > fLockOnBreakRange)
			Set_LockOnTarget(nullptr);
		else
			m_vLockOnPoint = float4_t(vPoint.x, vPoint.y, vPoint.z, 1.f);
	}

	if (!m_pLockOnTarget)
		m_vLockOnPoint.w = 0.f;

	if (m_pLockOnReticle)
	{
		float2_t vScreenPos{};
		float3_t vLockOnPos{ m_vLockOnPoint.x, m_vLockOnPoint.y, m_vLockOnPoint.z };

		if (m_vLockOnPoint.w > 0.f && CGameInstance::Get().World_To_Screen(vLockOnPos, vScreenPos))
		{
			m_pLockOnReticle->Set_Anchor(vScreenPos.x, vScreenPos.y);
			m_pLockOnReticle->Set_Visible(true);
		}
		else
		{
			m_pLockOnReticle->Set_Visible(false);
		}
	}

	if (m_isAligningToCamera)
	{
		if (m_pLockOnTarget ||
			Is_Ladder_State(static_cast<PLAYER_STATE>(m_iState)) ||
			Is_Bonfire_State(static_cast<PLAYER_STATE>(m_iState)) ||
			Is_Falling_State(static_cast<PLAYER_STATE>(m_iState)))
		{
			m_isAligningToCamera = false;
		}
		else
		{
			matrix_t matViewInv = XMLoadFloat4x4(CGameInstance::Get().Get_InverseTransform(D3DTS::VIEW));
			vector_t vCamLook = XMVector3Normalize(XMVectorSetY(matViewInv.r[ETOUI(STATE::LOOK)], 0.f));

			if (fabsf(Steer_Facing(vCamLook, fTimeDelta)) < 1.f)
				m_isAligningToCamera = false;
		}
	}
}

void CPlayer::Try_LockOn()
{
	constexpr f32_t fLockOnRange     = 20.f;
	constexpr f32_t fLockOnFovDegree = 35.f;

	matrix_t matViewInv = XMLoadFloat4x4(CGameInstance::Get().Get_InverseTransform(D3DTS::VIEW));
	vector_t vCamPos  = matViewInv.r[ETOUI(STATE::POSITION)];
	vector_t vCamLook = XMVector3Normalize(matViewInv.r[ETOUI(STATE::LOOK)]);

	vector_t vPlayerPos = m_pTransformCom->Get_State(STATE::POSITION);

	shared_ptr<ILockOnTarget> pBest = nullptr;
	f32_t fBestCos = cosf(XMConvertToRadians(fLockOnFovDegree));

	const tchar_t* pLayerTags[] = { TEXT("Layer_Monster"), TEXT("Layer_Boss") };

	for (const auto* pLayerTag : pLayerTags)
	{
		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), pLayerTag))
		{
			auto pTarget = dynamic_pointer_cast<ILockOnTarget>(pObj);
			if (!pTarget || pTarget->Is_LockOnDead())
				continue;

			float3_t vPointRaw = pTarget->Get_LockOnPosition();
			vector_t vPoint = XMVectorSetW(XMLoadFloat3(&vPointRaw), 1.f);

			if (XMVectorGetX(XMVector3Length(vPoint - vPlayerPos)) > fLockOnRange)
				continue;

			f32_t fCos = XMVectorGetX(XMVector3Dot(vCamLook, XMVector3Normalize(vPoint - vCamPos)));
			if (fCos <= fBestCos)
				continue;

			if (m_pCollisionCom)
			{
				vector_t vEye = vPlayerPos + XMVectorSet(0.f, 1.5f, 0.f, 0.f);
				vector_t vToPoint = vPoint - vEye;
				f32_t fToPointDist = XMVectorGetX(XMVector3Length(vToPoint));

				f32_t fHitDistance = {};
				if (fToPointDist > 0.001f &&
					m_pCollisionCom->Raycast(vEye, XMVector3Normalize(vToPoint), fToPointDist, &fHitDistance))
					continue;
			}

			fBestCos = fCos;
			pBest = pTarget;
		}
	}

	Set_LockOnTarget(pBest);
	m_isAligningToCamera = (nullptr == pBest);
}

void CPlayer::Set_LockOnTarget(shared_ptr<ILockOnTarget> pTarget)
{
	if (m_pLockOnTarget)
	{
		auto pOldHollow = dynamic_pointer_cast<CHollow>(m_pLockOnTarget);
		if (pOldHollow)
			pOldHollow->Set_LockedOn(false);
	}

	m_pLockOnTarget = pTarget;

	if (m_pLockOnTarget)
	{
		auto pNewHollow = dynamic_pointer_cast<CHollow>(m_pLockOnTarget);
		if (pNewHollow)
			pNewHollow->Set_LockedOn(true);
	}
}

void CPlayer::Face_LockOnTarget(f32_t fTimeDelta)
{
	vector_t vToTarget = XMVectorSetY(XMLoadFloat4(&m_vLockOnPoint) - m_pTransformCom->Get_State(STATE::POSITION), 0.f);

	if (XMVectorGetX(XMVector3LengthSq(vToTarget)) < 0.0001f)
		return;

	Steer_Facing(XMVector3Normalize(vToTarget), fTimeDelta);
}

f32_t CPlayer::Steer_Facing(fvector_t vTargetLook, f32_t fTimeDelta)
{
	vector_t vCurLook = XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f));

	f32_t fDot   = XMVectorGetX(XMVector3Dot(vCurLook, vTargetLook));
	f32_t fCross = XMVectorGetY(XMVector3Cross(vCurLook, vTargetLook));
	f32_t fAngle = XMConvertToDegrees(acosf(max(-1.f, min(1.f, fDot))));
	fAngle = (fCross < 0.f) ? -fAngle : fAngle;

	constexpr f32_t fFacingSteerSpeed = 720.f;
	f32_t fSteer = max(-fFacingSteerSpeed * fTimeDelta, min(fFacingSteerSpeed * fTimeDelta, fAngle));
	matrix_t matSteer = XMMatrixRotationY(XMConvertToRadians(fSteer));

	m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(m_pTransformCom->Get_State(STATE::LOOK),  matSteer)));
	m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(m_pTransformCom->Get_State(STATE::RIGHT), matSteer)));

	return fAngle;
}

void CPlayer::Update_State(f32_t fTimeDelta)
{
	auto	pLeg = static_cast<CLeg_Player*>(Find_PartObject(TEXT("Part_Leg")));

	bool_t	isLBDown = 0 != (CGameInstance::Get().Get_DIMouseState(DIM::LB) & 0x80);
	bool_t	isLBPressed = isLBDown && false == m_isPrevLBDown;
	m_isPrevLBDown = isLBDown;

	bool_t	isShiftDown = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_LSHIFT) & 0x80);
	bool_t	isShiftPressed = isShiftDown && false == m_isPrevShiftDown;
	m_isPrevShiftDown = isShiftDown;

	bool_t	isRBDown = 0 != (CGameInstance::Get().Get_DIMouseState(DIM::RB) & 0x80);

	bool_t	isRDown = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_R) & 0x80);
	bool_t	isRPressed = isRDown && false == m_isPrevRDown;
	m_isPrevRDown = isRDown;

	bool_t	isEDown = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_E) & 0x80);
	bool_t	isEPressed = isEDown && false == m_isPrevEDown;
	m_isPrevEDown = isEDown;

	constexpr f32_t	fSpaceTapThreshold = 0.2f;
	constexpr f32_t	fRunRollGraceDuration = 0.25f;
	bool_t	isSpaceDown = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_SPACE) & 0x80);
	bool_t	isSpaceReleased = false == isSpaceDown && m_isPrevSpaceDown;
	bool_t	isSpaceTap = isSpaceReleased && m_fSpaceHeldTime < fSpaceTapThreshold;
	bool_t	isSpaceHeldLong = isSpaceDown && m_fSpaceHeldTime >= fSpaceTapThreshold;

	m_fSpaceHeldTime = isSpaceDown ? (m_fSpaceHeldTime + fTimeDelta) : 0.f;
	m_isPrevSpaceDown = isSpaceDown;
	m_fRunRollGrace = max(0.f, m_fRunRollGrace - fTimeDelta);

	bool_t	isMustFinish = false == Is_Loop_State(static_cast<PLAYER_STATE>(m_iState)) && false == Is_Interruptible_State(static_cast<PLAYER_STATE>(m_iState));
	f32_t	fAnimProgress = pLeg->Get_Animation_Progress();
	f32_t	fCancelThreshold = Get_CancelThreshold(static_cast<PLAYER_STATE>(m_iState));

	bool_t	isCancelLocked = isMustFinish && fAnimProgress < fCancelThreshold;
	bool_t	isStillPlaying = isMustFinish && fAnimProgress < 1.f;

	vector_t vInputDir = XMVectorZero();

	if (false == isCancelLocked)
	{
		matrix_t matViewInv = XMLoadFloat4x4(CGameInstance::Get().Get_InverseTransform(D3DTS::VIEW));
		vector_t vCamLook   = XMVector3Normalize(XMVectorSetY(matViewInv.r[ETOUI(STATE::LOOK)],  0.f));
		vector_t vCamRight  = XMVector3Normalize(XMVectorSetY(matViewInv.r[ETOUI(STATE::RIGHT)], 0.f));

		if (CGameInstance::Get().Get_DIKeyState(DIK_W) & 0x80)
			vInputDir = XMVectorAdd(vInputDir, vCamLook);

		if (CGameInstance::Get().Get_DIKeyState(DIK_S) & 0x80)
			vInputDir = XMVectorSubtract(vInputDir, vCamLook);

		if (CGameInstance::Get().Get_DIKeyState(DIK_A) & 0x80)
			vInputDir = XMVectorSubtract(vInputDir, vCamRight);

		if (CGameInstance::Get().Get_DIKeyState(DIK_D) & 0x80)
			vInputDir = XMVectorAdd(vInputDir, vCamRight);
	}

	bool_t bHasMovInput = XMVectorGetX(XMVector3LengthSq(vInputDir)) > 0.001f;

	if (m_pInteractHUD)
	{
		auto pNearbyInteractable = (ETOUI(PLAYER_STATE::IDLE) == m_iState)
			? Find_Nearby<IInteractable>(m_pTransformCom) : nullptr;

		const wchar_t* pInteractText = pNearbyInteractable ? pNearbyInteractable->Get_InteractText(*this) : nullptr;
		m_pInteractHUD->Set_Text(pInteractText ? pInteractText : TEXT(""));
	}

	if (Is_Ladder_State(static_cast<PLAYER_STATE>(m_iState)))
	{
		Update_LadderTransitions(isStillPlaying);
	}
	else if (Is_Bonfire_State(static_cast<PLAYER_STATE>(m_iState)))
	{
		Update_BonfireTransitions(isStillPlaying, isEPressed, bHasMovInput);
	}
	else if (Is_Falling_State(static_cast<PLAYER_STATE>(m_iState)))
	{
		/* 낙하 중엔 이동/구르기 등 다른 입력으로 상태 전환 금지 — 착지는 Update_Freefall에서만 처리 */
		if (ETOUI(PLAYER_STATE::FREEFALL) == m_iState && isLBPressed)
		{
			m_iState = ETOUI(PLAYER_STATE::FALL_ATTACK_READY);
			m_bAttackHasHit = false;
		}
		else if (ETOUI(PLAYER_STATE::FALL_ATTACK_READY) == m_iState && false == isStillPlaying)
			m_iState = ETOUI(PLAYER_STATE::FALL_ATTACK);
	}
	else if (auto pInteractable = (isEPressed && ETOUI(PLAYER_STATE::IDLE) == m_iState)
		? Find_Nearby<IInteractable>(m_pTransformCom) : nullptr)
	{
		pInteractable->Interact(*this);
	}
	else if (auto pFrontstabTarget = (isLBPressed && false == isCancelLocked)
		? Find_FrontstabTarget(m_pTransformCom) : nullptr)
	{
		m_iState = ETOUI(PLAYER_STATE::GRAB);
		m_bAttackHasHit = false;
		pFrontstabTarget->Trigger_Frontstab();
		CGameInstance::Get().Play_Sound(TEXT("SE_kill-pre"), 0.8f);   /* 리포스트 공격 입력 */
	}
	else if (auto pBackstabTarget = (isLBPressed && false == isCancelLocked)
		? Find_BackstabTarget(m_pTransformCom) : nullptr)
	{
		m_iState = ETOUI(PLAYER_STATE::GRAB);
		m_bAttackHasHit = false;
		pBackstabTarget->Trigger_Backstab();
		CGameInstance::Get().Play_Sound(TEXT("SE_kill-pre"), 0.8f);   /* 처형 공격 입력 */
	}
	else if (isLBPressed && false == isCancelLocked)
	{
		m_iState = (ETOUI(PLAYER_STATE::ATTACK_1) == m_iState) ? ETOUI(PLAYER_STATE::ATTACK_2) : ETOUI(PLAYER_STATE::ATTACK_1);
		m_bAttackHasHit = false;
	}
	else if (isShiftPressed && ETOUI(PLAYER_STATE::SHIELD_UP) == m_iState)
	{
		m_iState = ETOUI(PLAYER_STATE::PARRY);
	}
	else if (isSpaceTap && ETOUI(PLAYER_STATE::IDLE) == m_iState)
	{
		m_iState = ETOUI(PLAYER_STATE::BACKSTEP);
		Play_LandSound();
	}
	else if (isSpaceTap && 0.f < m_fRunRollGrace)
	{
		m_iState = ETOUI(PLAYER_STATE::JUMP_ROLL);
		CGameInstance::Get().Play_Sound(TEXT("SE_body-armor-rolling"), 0.6f);
	}
	else if (isSpaceTap && (ETOUI(PLAYER_STATE::WALK_FORWARD) == m_iState || ETOUI(PLAYER_STATE::JOG_FORWARD) == m_iState ||
		ETOUI(PLAYER_STATE::JOG_BACKWARD) == m_iState || ETOUI(PLAYER_STATE::JOG_LEFT) == m_iState || ETOUI(PLAYER_STATE::JOG_RIGHT) == m_iState))
	{
		if (m_vLockOnPoint.w > 0.f && bHasMovInput)
		{
			/* 락온 중엔 입력 방향을 정면 기준 4방으로 스냅해 방향별 구르기 선택 */
			vector_t vLook  = XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK),  0.f));
			vector_t vRight = XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::RIGHT), 0.f));
			vector_t vDir   = XMVector3Normalize(vInputDir);

			f32_t fForward = XMVectorGetX(XMVector3Dot(vDir, vLook));
			f32_t fRight   = XMVectorGetX(XMVector3Dot(vDir, vRight));

			m_iState = (fabsf(fForward) >= fabsf(fRight))
				? ETOUI(0.f <= fForward ? PLAYER_STATE::ROLL_FORWARD : PLAYER_STATE::ROLL_BACKWARD)
				: ETOUI(0.f <= fRight ? PLAYER_STATE::ROLL_RIGHT : PLAYER_STATE::ROLL_LEFT);
		}
		else
			m_iState = ETOUI(PLAYER_STATE::ROLL_FORWARD);

		CGameInstance::Get().Play_Sound(TEXT("SE_body-armor-rolling"), 0.6f);
	}
	else if (isRBDown && false == isCancelLocked && false == bHasMovInput)
	{
		m_iState = ETOUI(PLAYER_STATE::SHIELD_UP);
	}
	else if (isRPressed && ETOUI(PLAYER_STATE::IDLE) == m_iState && m_pInventory->Get_Count(ITEM_ID::ESTUS_FLASK) > 0)
	{
		m_iState = ETOUI(PLAYER_STATE::POTION_HOLD);
		m_pInventory->Remove_Item(ITEM_ID::ESTUS_FLASK);
		Refresh_PotionSlot();

		CGameInstance::Get().Play_Sound(TEXT("SE_EST-drink"), 0.5f);
	}
	else if (bHasMovInput)
	{
		if (m_vLockOnPoint.w > 0.f && false == isSpaceHeldLong)
		{
			Face_LockOnTarget(fTimeDelta);

			vector_t vLook  = XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK),  0.f));
			vector_t vRight = XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::RIGHT), 0.f));
			vector_t vDir   = XMVector3Normalize(vInputDir);

			f32_t fForward = XMVectorGetX(XMVector3Dot(vDir, vLook));
			f32_t fRight   = XMVectorGetX(XMVector3Dot(vDir, vRight));

			m_iState = (fabsf(fForward) >= fabsf(fRight))
				? ETOUI(0.f <= fForward ? PLAYER_STATE::JOG_FORWARD : PLAYER_STATE::JOG_BACKWARD)
				: ETOUI(0.f <= fRight ? PLAYER_STATE::JOG_RIGHT : PLAYER_STATE::JOG_LEFT);
		}
		else
		{
			vector_t vTargetLook = XMVector3Normalize(vInputDir);
			vector_t vCurLook = XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f));

			f32_t fDot   = XMVectorGetX(XMVector3Dot(vCurLook, vTargetLook));
			f32_t fCross = XMVectorGetY(XMVector3Cross(vCurLook, vTargetLook));
			f32_t fAngle = XMConvertToDegrees(acosf(max(-1.f, min(1.f, fDot))));
			fAngle = (fCross < 0.f) ? -fAngle : fAngle;

			constexpr f32_t fFacingSteerSpeed = 720.f;
			f32_t fSteer = max(-fFacingSteerSpeed * fTimeDelta, min(fFacingSteerSpeed * fTimeDelta, fAngle));
			matrix_t matSteer = XMMatrixRotationY(XMConvertToRadians(fSteer));

			m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(m_pTransformCom->Get_State(STATE::LOOK),  matSteer)));
			m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(m_pTransformCom->Get_State(STATE::RIGHT), matSteer)));

			m_iState = isSpaceHeldLong ? ETOUI(PLAYER_STATE::RUN_FORWARD) : ETOUI(PLAYER_STATE::JOG_FORWARD);

			if (isSpaceHeldLong)
				m_fRunRollGrace = fRunRollGraceDuration;
		}
	}
	else if (isStillPlaying)
	{
	}
	else if (false == Is_Loop_State(static_cast<PLAYER_STATE>(m_iState)))
	{
		/* 에스투스 마시기 모션이 끝나는 순간 HP 회복 */
		if (ETOUI(PLAYER_STATE::POTION_DRINK) == m_iState)
		{
			constexpr f32_t fEstusHeal = 150.f;
			m_fHP = min(m_fMaxHP, m_fHP + fEstusHeal);

			if (m_pHPGauge)
				m_pHPGauge->Set_FillRatio(m_fHP / m_fMaxHP);
		}

		m_iState = ETOUI(Get_NextState(static_cast<PLAYER_STATE>(m_iState)));
	}
	else if (ETOUI(PLAYER_STATE::RUN_FORWARD) == m_iState)
	{
		m_iState = ETOUI(PLAYER_STATE::RUN_STOP);
	}
	else
	{
		m_iState = ETOUI(PLAYER_STATE::IDLE);
	}

	if (m_vLockOnPoint.w > 0.f && ETOUI(PLAYER_STATE::IDLE) == m_iState)
		Face_LockOnTarget(fTimeDelta);

	const char_t* pShieldMaskBones[] = {
		"L_Clavicle", "L_UpperArm", "LUpArmTwist", "L_Forearm", "L_ForeTwist", "L_Shoulderpad", "L_Shield"
	};

	bool_t isShieldOverlay = isRBDown && Is_Locomotion_State(static_cast<PLAYER_STATE>(m_iState));

	const wchar_t* pPartTags[] = { TEXT("Part_Body"), TEXT("Part_Head"), TEXT("Part_Arm"), TEXT("Part_Leg") };
	for (const auto* pPartTag : pPartTags)
	{
		auto pModel = static_pointer_cast<CModel>(m_PartObjects[pPartTag]->Get_Component(TEXT("Com_Model")));

		if (isShieldOverlay)
			pModel->Set_OverlayAnimation(ETOUI(PLAYER_STATE::SHIELD_UP), pShieldMaskBones, _countof(pShieldMaskBones), "Spine1");
		else
			pModel->Clear_OverlayAnimation();
	}
}

void CPlayer::Update_LadderTransitions(bool_t isStillPlaying)
{
	uint32_t iStateBeforeTransition = m_iState;

	bool_t isDownHeld = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_S) & 0x80);
	bool_t isUpHeld   = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_W) & 0x80);
	bool_t isIdleState = (ETOUI(PLAYER_STATE::LADDER_IDLE_1) == m_iState) || (ETOUI(PLAYER_STATE::LADDER_IDLE_2) == m_iState);
	bool_t isAscendStep = (ETOUI(PLAYER_STATE::LADDER_UP_1) == m_iState) || (ETOUI(PLAYER_STATE::LADDER_UP_2) == m_iState);
	bool_t isDescendStep = (ETOUI(PLAYER_STATE::LADDER_DOWN_1) == m_iState) || (ETOUI(PLAYER_STATE::LADDER_DOWN_2) == m_iState);

	constexpr f32_t fLadderTopReachThreshold = 0.2f;
	constexpr f32_t fLadderBottomReachThreshold = 0.8f;

	bool_t isNearTop = isAscendStep && m_pCurrentLadder
		&& XMVectorGetY(m_pTransformCom->Get_State(STATE::POSITION)) >= XMVectorGetY(m_pCurrentLadder->Get_TopPosition()) - fLadderTopReachThreshold;
	bool_t isNearBottom = isDescendStep && m_pCurrentLadder
		&& XMVectorGetY(m_pTransformCom->Get_State(STATE::POSITION)) <= XMVectorGetY(m_pCurrentLadder->Get_BottomPosition()) + fLadderBottomReachThreshold;

	if (isNearTop)
	{
		m_iState = (ETOUI(PLAYER_STATE::LADDER_UP_1) == m_iState)
			? ETOUI(PLAYER_STATE::LADDER_UP_END_1) : ETOUI(PLAYER_STATE::LADDER_UP_END_2);
	}
	else if (isNearBottom)
	{
		m_iState = (ETOUI(PLAYER_STATE::LADDER_DOWN_1) == m_iState)
			? ETOUI(PLAYER_STATE::LADDER_DOWN_END_1) : ETOUI(PLAYER_STATE::LADDER_DOWN_END_2);
	}
	else if (isIdleState && isDownHeld)
	{
		m_iState = (ETOUI(PLAYER_STATE::LADDER_IDLE_1) == m_iState)
			? ETOUI(PLAYER_STATE::LADDER_DOWN_1) : ETOUI(PLAYER_STATE::LADDER_DOWN_2);
	}
	else if (isIdleState && isUpHeld)
	{
		m_iState = (ETOUI(PLAYER_STATE::LADDER_IDLE_1) == m_iState)
			? ETOUI(PLAYER_STATE::LADDER_UP_1) : ETOUI(PLAYER_STATE::LADDER_UP_2);
	}
	else if (false == isStillPlaying)
	{
		switch (static_cast<PLAYER_STATE>(m_iState))
		{
		case PLAYER_STATE::LADDER_DOWN_START:
			m_iState = isDownHeld ? ETOUI(PLAYER_STATE::LADDER_DOWN_1) : ETOUI(PLAYER_STATE::LADDER_IDLE_1);
			break;

		case PLAYER_STATE::LADDER_UP_START:
			m_iState = isUpHeld ? ETOUI(PLAYER_STATE::LADDER_UP_1) : ETOUI(PLAYER_STATE::LADDER_IDLE_1);
			break;

		case PLAYER_STATE::LADDER_DOWN_1:
			m_iState = isDownHeld ? ETOUI(PLAYER_STATE::LADDER_DOWN_2) : ETOUI(PLAYER_STATE::LADDER_IDLE_2);
			break;

		case PLAYER_STATE::LADDER_DOWN_2:
			m_iState = isDownHeld ? ETOUI(PLAYER_STATE::LADDER_DOWN_1) : ETOUI(PLAYER_STATE::LADDER_IDLE_1);
			break;

		case PLAYER_STATE::LADDER_UP_1:
			m_iState = isUpHeld ? ETOUI(PLAYER_STATE::LADDER_UP_2) : ETOUI(PLAYER_STATE::LADDER_IDLE_2);
			break;

		case PLAYER_STATE::LADDER_UP_2:
			m_iState = isUpHeld ? ETOUI(PLAYER_STATE::LADDER_UP_1) : ETOUI(PLAYER_STATE::LADDER_IDLE_1);
			break;

		case PLAYER_STATE::LADDER_UP_END_1:
		case PLAYER_STATE::LADDER_UP_END_2:
		case PLAYER_STATE::LADDER_DOWN_END_1:
		case PLAYER_STATE::LADDER_DOWN_END_2:
			m_iState = ETOUI(PLAYER_STATE::IDLE);
			m_pCurrentLadder = nullptr;
			break;
		}
	}

	if (iStateBeforeTransition != m_iState)
	{
		m_isSkipNextBlend = true;

		XMStoreFloat4(&m_vLadderRefLook,  m_pTransformCom->Get_State(STATE::LOOK));
		XMStoreFloat4(&m_vLadderRefRight, m_pTransformCom->Get_State(STATE::RIGHT));
	}
}

void CPlayer::Update_BonfireTransitions(bool_t isStillPlaying, bool_t isEPressed, bool_t bHasMovInput)
{
	uint32_t iStateBeforeTransition = m_iState;

	bool_t isBonfireIdle = ETOUI(PLAYER_STATE::BONFIRE_IDLE) == m_iState;
	bool_t isLeaveHeld = isEPressed || bHasMovInput;

	if (isBonfireIdle && isLeaveHeld)
	{
		m_iState = ETOUI(PLAYER_STATE::BONFIRE_STAND);
	}
	else if (false == isStillPlaying)
	{
		switch (static_cast<PLAYER_STATE>(m_iState))
		{
		case PLAYER_STATE::BONFIRE_IGNITE:
			m_iState = ETOUI(PLAYER_STATE::IDLE);
			m_pCurrentBonfire = nullptr;
			break;

		case PLAYER_STATE::BONFIRE_SIT:
			m_iState = ETOUI(PLAYER_STATE::BONFIRE_IDLE);
			break;

		case PLAYER_STATE::BONFIRE_STAND:
			m_iState = ETOUI(PLAYER_STATE::IDLE);
			m_pCurrentBonfire = nullptr;
			break;
		}
	}

	if (iStateBeforeTransition != m_iState)
		m_isSkipNextBlend = true;
}

void CPlayer::Enter_ItemPickup()
{
	m_iState = ETOUI(PLAYER_STATE::ITEM_PICKUP);

	Refresh_PotionSlot();
}

void CPlayer::Refresh_PotionSlot()
{
	if (!m_pPotionSlotIcon)
		return;

	ITEM_ID ePotionID = Get_EquippedPotionID();
	m_pPotionSlotIcon->Set_Item(ePotionID);

	if (ITEM_ID::ESTUS_FLASK == ePotionID)
		m_bEstusUnlocked = true;

	if (ITEM_ID::END != ePotionID)
		m_pPotionSlotIcon->Set_Label(CItem::Get_ItemName(ePotionID), m_pInventory->Get_Count(ePotionID));
}

void CPlayer::Equip_Weapon(ITEM_ID eWeaponID)
{
	if (!m_pInventory->Has_Item(eWeaponID))
		return;

	m_eEquippedWeaponID = eWeaponID;

	static_pointer_cast<CWeapon>(m_PartObjects[TEXT("Part_Weapon")])->Change_Weapon(eWeaponID);

	if (m_pWeaponSlotIcon)
		m_pWeaponSlotIcon->Set_Item(eWeaponID);

	if (m_pEquipWindowWeaponIcon)
		m_pEquipWindowWeaponIcon->Set_Item(eWeaponID);
}

void CPlayer::Equip_Shield()
{
	if (!m_pInventory->Has_Item(ITEM_ID::SPIDER_SHIELD))
		return;

	m_bShieldEquipped = true;

	if (m_pShieldSlotIcon)
		m_pShieldSlotIcon->Set_Item(ITEM_ID::SPIDER_SHIELD);

	if (m_pEquipWindowShieldIcon)
		m_pEquipWindowShieldIcon->Set_Item(ITEM_ID::SPIDER_SHIELD);
}

ITEM_ID CPlayer::Get_EquippedPotionID() const
{
	return m_pInventory->Has_Item(ITEM_ID::ESTUS_FLASK) ? ITEM_ID::ESTUS_FLASK : ITEM_ID::END;
}

void CPlayer::Set_EquipIcons(shared_ptr<CHUD_Slot_Icon> pWeaponIcon, shared_ptr<CHUD_Slot_Icon> pShieldIcon, shared_ptr<CHUD_Slot_Icon> pPotionIcon)
{
	m_pWeaponSlotIcon = pWeaponIcon;
	m_pShieldSlotIcon = pShieldIcon;
	m_pPotionSlotIcon = pPotionIcon;

	if (m_pWeaponSlotIcon)
		m_pWeaponSlotIcon->Set_Item(m_eEquippedWeaponID);

	if (m_pShieldSlotIcon)
		m_pShieldSlotIcon->Set_Item(Get_EquippedShieldID());

	Refresh_PotionSlot();
}

void CPlayer::Set_HPGauge(shared_ptr<CHUD_Gauge> pHPGauge)
{
	m_pHPGauge = pHPGauge;

	if (m_pHPGauge)
		m_pHPGauge->Set_FillRatio(m_fHP / m_fMaxHP);
}

void CPlayer::Set_EquipWindowIcons(shared_ptr<CHUD_Slot_Icon> pWeaponIcon, shared_ptr<CHUD_Slot_Icon> pShieldIcon)
{
	m_pEquipWindowWeaponIcon = pWeaponIcon;
	m_pEquipWindowShieldIcon = pShieldIcon;

	if (m_pEquipWindowWeaponIcon)
		m_pEquipWindowWeaponIcon->Set_Item(m_eEquippedWeaponID);

	if (m_pEquipWindowShieldIcon)
		m_pEquipWindowShieldIcon->Set_Item(Get_EquippedShieldID());
}

void CPlayer::Show_ItemGain(ITEM_ID eItemID, int32_t iCount)
{
	if (m_pGainHUD)
		m_pGainHUD->Show(eItemID, iCount);

	Refresh_PotionSlot();
}

void CPlayer::Open_WeaponSelection()
{
	if (!m_pEquipWindowObject)
		return;

	CGameInstance::Get().Play_Sound(TEXT("SE_cursol_CURSOL_SELECT"), 0.5f);

	constexpr ITEM_ID eWeaponItems[] = { ITEM_ID::STRAIGHT_SWORD_HILT, ITEM_ID::DRAKE_SWORD };

	vector<ITEM_ID> Owned;
	for (ITEM_ID eItemID : eWeaponItems)
		if (m_pInventory->Has_Item(eItemID))
			Owned.push_back(eItemID);

	m_pEquipWindowObject->Show_Selection(Owned, [this](ITEM_ID eItemID) { Equip_Weapon(eItemID); });
}

void CPlayer::Open_ShieldSelection()
{
	if (!m_pEquipWindowObject)
		return;

	CGameInstance::Get().Play_Sound(TEXT("SE_cursol_CURSOL_SELECT"), 0.5f);

	vector<ITEM_ID> Owned;
	if (m_pInventory->Has_Item(ITEM_ID::SPIDER_SHIELD))
		Owned.push_back(ITEM_ID::SPIDER_SHIELD);

	m_pEquipWindowObject->Show_Selection(Owned, [this](ITEM_ID) { Equip_Shield(); });
}

void CPlayer::Enter_Bonfire(shared_ptr<CBonfire> pBonfire)
{
	m_pCurrentBonfire = pBonfire;

	if (pBonfire->Is_Ignited())
	{
		m_iState = ETOUI(PLAYER_STATE::BONFIRE_SIT);

		/* 휴식 시 에스트병 충전 (획득한 적 있을 때만) */
		constexpr int32_t iMaxEstusCount = 5;
		int32_t iCurrentCount = m_pInventory->Get_Count(ITEM_ID::ESTUS_FLASK);

		if (m_bEstusUnlocked && iCurrentCount < iMaxEstusCount)
		{
			m_pInventory->Add_Item(ITEM_ID::ESTUS_FLASK, iMaxEstusCount - iCurrentCount);
			Refresh_PotionSlot();
		}

		CGameInstance::Get().Play_Sound(TEXT("SE_soulfire"), 0.5f);
	}
	else
	{
		pBonfire->Set_Ignited(true);
		m_iState = ETOUI(PLAYER_STATE::BONFIRE_IGNITE);

		CGameInstance::Get().Play_Sound(TEXT("Object_smain_superfire"), 0.5f);
	}
}

void CPlayer::Enter_Ladder(shared_ptr<CLadder> pLadder)
{
	constexpr f32_t fLadderTopMountOffset = -0.275f;
	constexpr f32_t fLadderBottomMountOffset = 0.65f;
	constexpr f32_t fLadderTopHeightOffset = 1.25f;
	constexpr f32_t fLadderBottomHeightOffset = -0.05f;

	auto pLadderTransform = pLadder->Get_Transform();
	vector_t vLadderLook  = pLadderTransform->Get_State(STATE::LOOK);
	vector_t vLadderRight = pLadderTransform->Get_State(STATE::RIGHT);

	f32_t fPlayerY   = XMVectorGetY(m_pTransformCom->Get_State(STATE::POSITION));
	f32_t fDistToTop    = fabsf(fPlayerY - XMVectorGetY(pLadder->Get_TopPosition()));
	f32_t fDistToBottom = fabsf(fPlayerY - XMVectorGetY(pLadder->Get_BottomPosition()));
	bool_t isNearLadderBottom = fDistToBottom <= fDistToTop;

	if (isNearLadderBottom)
	{
		vector_t vLadderPos = pLadderTransform->Get_State(STATE::POSITION) + vLadderLook * fLadderBottomMountOffset;

		vector_t vFacingLook  = -vLadderLook;
		vector_t vFacingRight = -vLadderRight;

		XMStoreFloat4(&m_vLadderRefLook,  vFacingLook);
		XMStoreFloat4(&m_vLadderRefRight, vFacingRight);

		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetY(vLadderPos, XMVectorGetY(pLadder->Get_BottomPosition()) + fLadderBottomHeightOffset));
		m_pTransformCom->Set_State(STATE::LOOK,  vFacingLook);
		m_pTransformCom->Set_State(STATE::RIGHT, vFacingRight);

		m_iState = ETOUI(PLAYER_STATE::LADDER_UP_START);
	}
	else
	{
		vector_t vLadderPos = pLadderTransform->Get_State(STATE::POSITION) + vLadderLook * fLadderTopMountOffset;

		XMStoreFloat4(&m_vLadderRefLook,  vLadderLook);
		XMStoreFloat4(&m_vLadderRefRight, vLadderRight);

		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetY(vLadderPos, XMVectorGetY(pLadder->Get_TopPosition()) + fLadderTopHeightOffset));
		m_pTransformCom->Set_State(STATE::LOOK,  vLadderLook);
		m_pTransformCom->Set_State(STATE::RIGHT, vLadderRight);

		m_iState = ETOUI(PLAYER_STATE::LADDER_DOWN_START);
	}

	m_pCurrentLadder = pLadder;
}

void CPlayer::Update_Freefall(f32_t fTimeDelta)
{
	constexpr f32_t fGravity = 15.f;
	constexpr f32_t fLandingSkin = 0.05f;
	constexpr f32_t fWallCheckHeight = 1.f;
	constexpr f32_t fFallHorizontalDrag = 1.5f;

	m_fFallSpeed += fGravity * fTimeDelta;

	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);

	vector_t vHorizontalVelocity = XMLoadFloat3(&m_vFallHorizontalVelocity) * expf(-fFallHorizontalDrag * fTimeDelta);
	XMStoreFloat3(&m_vFallHorizontalVelocity, vHorizontalVelocity);
	vector_t vHorizontalDelta = vHorizontalVelocity * fTimeDelta;

	f32_t fStepDistance = m_fFallSpeed * fTimeDelta;

	f32_t fHorizontalDist = XMVectorGetX(XMVector3Length(vHorizontalDelta));
	if (fHorizontalDist > 0.0001f)
	{
		vector_t vDir = XMVector3Normalize(vHorizontalDelta);
		f32_t fWallHitDist = {};
		if (m_pCollisionCom->Raycast(vPos + XMVectorSet(0.f, fWallCheckHeight, 0.f, 0.f), vDir, fHorizontalDist, &fWallHitDist))
		{
			vHorizontalDelta = XMVectorZero();
			m_vFallHorizontalVelocity = {};
		}
	}

	f32_t fHitDistance = {};

	if (m_pCollisionCom->Raycast(vPos, XMVectorSet(0.f, -1.f, 0.f, 0.f), fStepDistance, &fHitDistance) && fLandingSkin < fHitDistance)
	{
		vector_t vLandPos = vPos + vHorizontalDelta - XMVectorSet(0.f, fHitDistance, 0.f, 0.f);
		m_pTransformCom->Set_State(STATE::POSITION, vLandPos);

		f32_t fFallDistance = m_fFallStartHeight - XMVectorGetY(vLandPos);
		m_iState = (6.f < fFallDistance) ? ETOUI(PLAYER_STATE::LAND_HIGH)
			: (3.f < fFallDistance) ? ETOUI(PLAYER_STATE::LAND_MID)
			: ETOUI(PLAYER_STATE::LAND_LOW);

		Play_LandSound();

		m_fFallSpeed = 0.f;
		m_vFallHorizontalVelocity = {};
	}
	else
	{
		m_pTransformCom->Set_State(STATE::POSITION, vPos + vHorizontalDelta - XMVectorSet(0.f, fStepDistance, 0.f, 0.f));
	}
}

void CPlayer::Update_Walk(f32_t fTimeDelta)
{
	constexpr f32_t fStepHeight = 0.5f;
	constexpr f32_t fMaxFallCheckDistance = 50.f;
	constexpr f32_t fWallCheckHeight = 0.5f;
	constexpr f32_t fWallCheckHeightHigh = 2.f;
	constexpr f32_t fWallStopMargin = 0.5f;
	constexpr f32_t fHalfShoulderWidth = 0.25f;

	auto	pLeg = static_cast<CLeg_Player*>(Find_PartObject(TEXT("Part_Leg")));

	vector_t vWorldRootMotionDelta = XMVector3TransformNormal(pLeg->Get_RootMotionDelta(), XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);

	if (ETOUI(PLAYER_STATE::FALL_ATTACK_LANDING) == m_iState)
	{
		constexpr f32_t fLandingFallScale = 1.15f;

		vWorldRootMotionDelta = XMVectorSetY(vWorldRootMotionDelta, XMVectorGetY(vWorldRootMotionDelta) * fLandingFallScale);
		m_pTransformCom->Set_State(STATE::POSITION, vPos + vWorldRootMotionDelta);
		return;
	}

	vector_t vMoveDelta2D = XMVectorSetY(vWorldRootMotionDelta, 0.f);
	f32_t fMoveDistance = XMVectorGetX(XMVector3Length(vMoveDelta2D));

	constexpr f32_t fProbeExt    = 0.2f;
	constexpr f32_t fProbeRange  = 2.f * fStepHeight + 0.5f;
	const vector_t vProbeOffsets[5] = {
		XMVectorSet(      0.f, 0.f,       0.f, 0.f),
		XMVectorSet( fProbeExt, 0.f,  fProbeExt, 0.f),
		XMVectorSet( fProbeExt, 0.f, -fProbeExt, 0.f),
		XMVectorSet(-fProbeExt, 0.f,  fProbeExt, 0.f),
		XMVectorSet(-fProbeExt, 0.f, -fProbeExt, 0.f),
	};

	if (fMoveDistance < 0.0001f)
	{
		f32_t fStaticNearest = FLT_MAX;
		for (const auto& vOff : vProbeOffsets)
		{
			vector_t vOrigin = vPos + vOff + XMVectorSet(0.f, fStepHeight, 0.f, 0.f);
			f32_t fDist = {};
			if (m_pCollisionCom->Raycast(vOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), fProbeRange, &fDist))
				fStaticNearest = min(fStaticNearest, fDist);
		}
		if (fStaticNearest >= FLT_MAX)
		{
			m_iState = ETOUI(PLAYER_STATE::FREEFALL);
			m_fFallSpeed = 0.f;
			m_fFallStartHeight = XMVectorGetY(vPos);
			m_vFallHorizontalVelocity = {};
#ifdef _DEBUG
			wchar_t buf[256];
			swprintf_s(buf, L"[FREEFALL-A] 정지 중 지면 미감지 | pos=(%.2f, %.2f, %.2f)\n",
				XMVectorGetX(vPos), XMVectorGetY(vPos), XMVectorGetZ(vPos));
			OutputDebugStringW(buf);
#endif
		}
		return;
	}

	auto IsMoveBlocked = [&](vector_t vDelta) -> bool_t
	{
		f32_t fDist = XMVectorGetX(XMVector3Length(vDelta));
		if (fDist < 0.0001f)
			return false;

		vector_t vDir  = XMVector3Normalize(vDelta);
		vector_t vSide = XMVector3Normalize(XMVector3Cross(XMVectorSet(0.f, 1.f, 0.f, 0.f), vDir));
		f32_t fCheckDist = fDist + fWallStopMargin;
		f32_t fHitDist = {};

		const vector_t vOffsets[3] = { XMVectorZero(), vSide * fHalfShoulderWidth, vSide * -fHalfShoulderWidth };
		for (const auto& vOff : vOffsets)
		{
			bool_t bHitLow  = m_pCollisionCom->Raycast(vPos + vOff + XMVectorSet(0.f, fWallCheckHeight,     0.f, 0.f), vDir, fCheckDist, &fHitDist);
			bool_t bHitHigh = m_pCollisionCom->Raycast(vPos + vOff + XMVectorSet(0.f, fWallCheckHeightHigh, 0.f, 0.f), vDir, fCheckDist, &fHitDist);

			if (bHitLow && bHitHigh)
				return true;
		}

		return CGameInstance::Get().Check_Collision(m_pTransformCom, vPos + vDelta, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
	};

	vector_t vSlideDelta = XMVectorZero();
	if (false == IsMoveBlocked(vMoveDelta2D))
	{
		vSlideDelta = vMoveDelta2D;
	}
	else
	{
		vector_t vDeltaX = XMVectorSetZ(vMoveDelta2D, 0.f);
		vector_t vDeltaZ = XMVectorSetX(vMoveDelta2D, 0.f);

		if (false == IsMoveBlocked(vDeltaX))
			vSlideDelta = XMVectorAdd(vSlideDelta, vDeltaX);
		if (false == IsMoveBlocked(vDeltaZ))
			vSlideDelta = XMVectorAdd(vSlideDelta, vDeltaZ);
	}

	if (XMVectorGetX(XMVector3LengthSq(vSlideDelta)) < 0.0001f * 0.0001f)
		return;

	vector_t vNewPos = vPos + vSlideDelta;

	f32_t fNearestDist = FLT_MAX;
	for (const auto& vOff : vProbeOffsets)
	{
		vector_t vOrigin = vNewPos + vOff + XMVectorSet(0.f, fStepHeight, 0.f, 0.f);
		f32_t fDist = {};
		if (m_pCollisionCom->Raycast(vOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), fProbeRange, &fDist))
			fNearestDist = min(fNearestDist, fDist);
	}

	if (fNearestDist < FLT_MAX)
	{
		constexpr f32_t fGroundSnapSpeed = 12.f;
		f32_t fTargetY   = XMVectorGetY(vNewPos) + fStepHeight - fNearestDist;
		f32_t fCurrentY  = XMVectorGetY(vPos);
		f32_t fSmoothedY = fCurrentY + (fTargetY - fCurrentY) * min(1.f, fGroundSnapSpeed * fTimeDelta);
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetY(vNewPos, fSmoothedY));
		return;
	}

	f32_t fFarDist = {};
	if (false == m_pCollisionCom->Raycast(vNewPos + XMVectorSet(0.f, fStepHeight, 0.f, 0.f),
		XMVectorSet(0.f, -1.f, 0.f, 0.f), fMaxFallCheckDistance, &fFarDist))
		return;

	m_pTransformCom->Set_State(STATE::POSITION, vNewPos);
	m_iState = ETOUI(PLAYER_STATE::FREEFALL);
	m_fFallSpeed = 0.f;
	m_fFallStartHeight = XMVectorGetY(vNewPos);

	constexpr f32_t fMaxFallHorizontalSpeed = 5.f;
	vector_t vLaunchVelocity = vSlideDelta / fTimeDelta;
	f32_t fLaunchSpeed = XMVectorGetX(XMVector3Length(vLaunchVelocity));
	if (fLaunchSpeed > fMaxFallHorizontalSpeed)
		vLaunchVelocity = vLaunchVelocity * (fMaxFallHorizontalSpeed / fLaunchSpeed);

	XMStoreFloat3(&m_vFallHorizontalVelocity, vLaunchVelocity);
#ifdef _DEBUG
	wchar_t buf[256];
	swprintf_s(buf, L"[FREEFALL-B] 이동 후 절벽 감지 | prev=(%.2f, %.2f, %.2f) -> new=(%.2f, %.2f, %.2f) groundDist=%.2f\n",
		XMVectorGetX(vPos), XMVectorGetY(vPos), XMVectorGetZ(vPos),
		XMVectorGetX(vNewPos), XMVectorGetY(vNewPos), XMVectorGetZ(vNewPos),
		fFarDist);
	OutputDebugStringW(buf);
#endif
}

void CPlayer::Update_Ladder(f32_t fTimeDelta)
{
	auto	pLeg = static_cast<CLeg_Player*>(Find_PartObject(TEXT("Part_Leg")));

	matrix_t matRotDelta = XMMatrixRotationQuaternion(pLeg->Get_RootMotionRotationDelta());
	m_pTransformCom->Set_State(STATE::LOOK,  XMVector3Normalize(XMVector3TransformNormal(m_pTransformCom->Get_State(STATE::LOOK),  matRotDelta)));
	m_pTransformCom->Set_State(STATE::RIGHT, XMVector3Normalize(XMVector3TransformNormal(m_pTransformCom->Get_State(STATE::RIGHT), matRotDelta)));

	matrix_t matRootMotionRef = XMMatrixIdentity();
	matRootMotionRef.r[ETOUI(STATE::RIGHT)] = XMLoadFloat4(&m_vLadderRefRight);
	matRootMotionRef.r[ETOUI(STATE::UP)]    = XMVectorSet(0.f, 1.f, 0.f, 0.f);
	matRootMotionRef.r[ETOUI(STATE::LOOK)]  = XMLoadFloat4(&m_vLadderRefLook);

	vector_t vWorldRootMotionDelta = XMVector3TransformNormal(pLeg->Get_RootMotionDelta(), matRootMotionRef);
	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	m_pTransformCom->Set_State(STATE::POSITION, vPos + vWorldRootMotionDelta);
}

void CPlayer::Update_Menu()
{
	bool_t	isESCDown = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_ESCAPE) & 0x80);
	bool_t	isESCPressed = isESCDown && false == m_isPrevESCDown;
	m_isPrevESCDown = isESCDown;

	if (isESCPressed)
	{
		m_isCursorLocked = !m_isCursorLocked;
		CGameInstance::Get().Set_CursorLock(m_isCursorLocked);

		if (m_pMenuObject)
		{
			bool_t bMenuVisible = !m_isCursorLocked;
			m_pMenuObject->Set_Visible(bMenuVisible);

			/* 메뉴 열기=OK, 닫기=CANCEL (유저 토글 시에만) */
			CGameInstance::Get().Play_Sound(bMenuVisible ? TEXT("SE_cursol_CURSOL_OK") : TEXT("SE_cursol_CURSOL_CANCEL"));
		}
	}
}

void CPlayer::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

	LIGHT_DESC* pLightDesc = CGameInstance::Get().Get_LightDesc(1);
	if (nullptr != pLightDesc)
		pLightDesc->vPosition = *CGameInstance::Get().Get_CamPosition();

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

#ifdef _DEBUG
	static bool_t s_isShowCollisionMesh = false;
	static bool_t s_isPrevF1Down = false;

	bool_t isF1Down = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_F1) & 0x80);
	if (isF1Down && false == s_isPrevF1Down)
		s_isShowCollisionMesh = !s_isShowCollisionMesh;
	s_isPrevF1Down = isF1Down;

	if (s_isShowCollisionMesh)
		CGameInstance::Get().Add_DebugComponent(m_pCollisionCom);

	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);

	if (ETOUI(PLAYER_STATE::FALL_ATTACK) == m_iState || ETOUI(PLAYER_STATE::FALL_ATTACK_READY) == m_iState)
		CGameInstance::Get().Add_DebugComponent(m_pFallAttackColliderCom);

	if (Is_Guarding())
		CGameInstance::Get().Add_DebugComponent(m_pGuardColliderCom);
#endif // _DEBUG
}

HRESULT CPlayer::Render()
{
	return S_OK;
}

void CPlayer::Update_Footstep()
{
	struct FOOTSTEP_CLIP { PLAYER_STATE eState; f32_t fContactA; f32_t fContactB; bool_t isRunSet; };

	/* 접지 타이밍은 LG_M_9500.bin 발 본 FK 파싱으로 확정한 값 (클립당 좌/우 접지 각 1회) */
	static constexpr FOOTSTEP_CLIP Clips[] = {
		{ PLAYER_STATE::WALK_FORWARD,	0.16f, 0.74f, false },
		{ PLAYER_STATE::WALK_BACKWARD,	0.33f, 0.82f, false },
		{ PLAYER_STATE::WALK_LEFT,		0.27f, 0.76f, false },
		{ PLAYER_STATE::WALK_RIGHT,		0.21f, 0.66f, false },
		{ PLAYER_STATE::JOG_FORWARD,	0.15f, 0.64f, true },
		{ PLAYER_STATE::JOG_BACKWARD,	0.48f, 0.85f, true },
		{ PLAYER_STATE::JOG_LEFT,		0.43f, 0.86f, true },
		{ PLAYER_STATE::JOG_RIGHT,		0.30f, 0.80f, true },
		{ PLAYER_STATE::RUN_FORWARD,	0.28f, 0.82f, true },
	};

	const FOOTSTEP_CLIP* pClip = nullptr;
	for (const auto& Clip : Clips)
	{
		if (ETOUI(Clip.eState) == m_iState)
		{
			pClip = &Clip;
			break;
		}
	}

	if (!pClip || m_iState != m_iPrevFootstepState)
	{
		m_iPrevFootstepState = m_iState;
		m_fPrevFootstepProgress = -1.f;

		if (!pClip)
			return;
	}

	auto pLegModel = static_pointer_cast<CModel>(CGameInstance::Get().Get_Component(
		ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player"), TEXT("Part_Leg"), TEXT("Com_Model"), 0));
	if (!pLegModel)
		return;

	f32_t fProgress = pLegModel->Get_CurrentAnimProgress();
	f32_t fPrev = m_fPrevFootstepProgress;
	m_fPrevFootstepProgress = fProgress;

	if (fPrev < 0.f)
		return;

	auto Crossed = [&](f32_t fMark)
	{
		if (fPrev <= fProgress)
			return fPrev < fMark && fMark <= fProgress;

		return fMark > fPrev || fMark <= fProgress; /* 루프 랩어라운드 */
	};

	if (!Crossed(pClip->fContactA) && !Crossed(pClip->fContactB))
		return;

	const char_t* pMaterial = nullptr;
	f32_t fHitDistance = {};
	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	m_pCollisionCom->Raycast(vPos + XMVectorSet(0.f, 0.5f, 0.f, 0.f), XMVectorSet(0.f, -1.f, 0.f, 0.f), 2.f, &fHitDistance, &pMaterial);

	struct FOOT_MAT { const char_t* pToken; const tchar_t* pSetKey; int32_t iNumWalk; int32_t iNumRun; };

	/* Collision.dat HKX 머티리얼 토큰 → 사운드 세트 (iNumRun 0이면 달리기도 걷기 세트 사용) */
	static constexpr FOOT_MAT Mats[] = {
		{ "Stone", TEXT("stone"), 3, 3 },
		{ "Soil",  TEXT("soil"),  3, 4 },
		{ "Grass", TEXT("grass"), 3, 3 },
		{ "Metal", TEXT("metal"), 3, 0 },
		{ "Water", TEXT("water"), 4, 3 },
		{ "Snow",  TEXT("soil"),  3, 4 },
		{ "Bone",  TEXT("soil"),  3, 4 },
		{ "Wood",  TEXT("wood"),  3, 3 },
	};

	const FOOT_MAT* pMat = &Mats[0];
	if (pMaterial)
	{
		for (const auto& Mat : Mats)
		{
			if (strstr(pMaterial, Mat.pToken))
			{
				pMat = &Mat;
				break;
			}
		}
	}

	bool_t isRunSet = pClip->isRunSet && 0 < pMat->iNumRun;
	int32_t iNumVariants = isRunSet ? pMat->iNumRun : pMat->iNumWalk;
	int32_t iVariant = min(iNumVariants, 1 + static_cast<int32_t>(CGameInstance::Get().Random(0.f, static_cast<f32_t>(iNumVariants))));

	tchar_t szSoundTag[64] = {};
	swprintf_s(szSoundTag, TEXT("SE_Foot_%s_%c%d"), pMat->pSetKey, isRunSet ? L'r' : L'w', iVariant);

	CGameInstance::Get().Play_Sound(szSoundTag, 0.3f);

	/* 발소리에 맞춰 갑옷 흔들리는 소리 (body-armor-1/2 랜덤, 발소리 아래로 깔림) */
	CGameInstance::Get().Play_Sound(
		CGameInstance::Get().Random() < 0.5f ? TEXT("SE_body-armor-1") : TEXT("SE_body-armor-2"), 0.25f);
}

void CPlayer::Update_RiposteSound()
{
	struct RIPOSTE_SFX { f32_t fProgress; const tchar_t* pTag; };
	static constexpr RIPOSTE_SFX Sfx[] = {
		{ 0.12f, TEXT("SE_kill1") },      /* 첫 찌르기 */
		{ 0.55f, TEXT("SE_kill-kick") },  /* 발로 차며 칼 빼기 */
		{ 0.63f, TEXT("SE_kill2") },      /* 칼 빼는 소리 */
	};

	if (m_iState != ETOUI(PLAYER_STATE::GRAB))
	{
		m_bRiposteSoundActive = false;
		return;
	}

	auto pArmModel = static_pointer_cast<CModel>(CGameInstance::Get().Get_Component(
		ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player"), TEXT("Part_Arm"), TEXT("Com_Model"), 0));
	if (!pArmModel)
		return;

	if (!m_bRiposteSoundActive)
	{
		m_bRiposteSoundActive = true;
		m_fPrevRiposteProgress = -1.f;
		m_iRiposteSoundMask = 0;
	}

	f32_t fProgress = pArmModel->Get_CurrentAnimProgress();
	f32_t fPrev = m_fPrevRiposteProgress;
	m_fPrevRiposteProgress = fProgress;

	if (fPrev < 0.f)
		return;

	for (int32_t i = 0; i < static_cast<int32_t>(_countof(Sfx)); ++i)
	{
		if (m_iRiposteSoundMask & (1u << i))
			continue;

		if (fPrev < Sfx[i].fProgress && Sfx[i].fProgress <= fProgress)
		{
			m_iRiposteSoundMask |= (1u << i);
			CGameInstance::Get().Play_Sound(Sfx[i].pTag, 0.8f);
		}
	}
}

void CPlayer::Update_LadderSound()
{
	/* 사다리 오르내릴 때 스텝(가로대)이 바뀔 때마다 철판 발소리 1회 (본인이 타는 거라 2D) */
	bool_t isStep =
		ETOUI(PLAYER_STATE::LADDER_UP_1)   == m_iState || ETOUI(PLAYER_STATE::LADDER_UP_2)   == m_iState ||
		ETOUI(PLAYER_STATE::LADDER_DOWN_1) == m_iState || ETOUI(PLAYER_STATE::LADDER_DOWN_2) == m_iState;

	if (!isStep)
	{
		m_iPrevLadderStepState = static_cast<uint32_t>(-1);
		return;
	}

	if (m_iState != m_iPrevLadderStepState)
	{
		m_iPrevLadderStepState = m_iState;

		tchar_t szTag[32] = {};
		swprintf_s(szTag, TEXT("SE_Foot_metal_w%d"), 1 + rand() % 3);
		CGameInstance::Get().Play_Sound(szTag, 0.5f);
	}
}

void CPlayer::Play_LandSound()
{
	const char_t* pMaterial = nullptr;
	f32_t fHitDistance = {};
	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	m_pCollisionCom->Raycast(vPos + XMVectorSet(0.f, 0.5f, 0.f, 0.f), XMVectorSet(0.f, -1.f, 0.f, 0.f), 2.f, &fHitDistance, &pMaterial);

	const tchar_t* pSetKey = TEXT("stone");
	if (pMaterial)
	{
		if (strstr(pMaterial, "Grass"))
			pSetKey = TEXT("grass");
		else if (strstr(pMaterial, "Wood"))
			pSetKey = TEXT("wood");
		else if (strstr(pMaterial, "Soil") || strstr(pMaterial, "Snow") || strstr(pMaterial, "Bone") || strstr(pMaterial, "Water"))
			pSetKey = TEXT("soil");
	}

	tchar_t szTag[64] = {};
	swprintf_s(szTag, TEXT("SE_Foot_%s_l"), pSetKey);
	CGameInstance::Get().Play_Sound(szTag, 0.5f);
}

HRESULT CPlayer::Ready_PartObjects()
{
	CBody_Player::BODY_DESC			Body_Desc{};
	Body_Desc.pParentMatrix = m_pTransformCom->Get_WorldMatrixPtr();
	Body_Desc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Body_Player"),
		TEXT("Part_Body"), &Body_Desc)))
		return E_FAIL;

	CHead_Player::HEAD_DESC			Head_Desc{};
	Head_Desc.pParentMatrix = m_pTransformCom->Get_WorldMatrixPtr();
	Head_Desc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Head_Player"),
		TEXT("Part_Head"), &Head_Desc)))
		return E_FAIL;

	CArm_Player::ARM_DESC			Arm_Desc{};
	Arm_Desc.pParentMatrix = m_pTransformCom->Get_WorldMatrixPtr();
	Arm_Desc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Arm_Player"),
		TEXT("Part_Arm"), &Arm_Desc)))
		return E_FAIL;

	CLeg_Player::LEG_DESC			Leg_Desc{};
	Leg_Desc.pParentMatrix = m_pTransformCom->Get_WorldMatrixPtr();
	Leg_Desc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Leg_Player"),
		TEXT("Part_Leg"), &Leg_Desc)))
		return E_FAIL;

	CWeapon::WEAPON_DESC		Weapon_Desc{};
	Weapon_Desc.pParentMatrix = m_PartObjects[TEXT("Part_Arm")]->Get_CombinedWorldMatrixPtr();
	Weapon_Desc.pParentState = &m_iState;
	Weapon_Desc.pSocketModel = static_pointer_cast<CModel>(m_PartObjects[TEXT("Part_Arm")]->Get_Component(TEXT("Com_Model")));
	Weapon_Desc.eWeaponID = m_eEquippedWeaponID;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Weapon"),
		TEXT("Part_Weapon"), &Weapon_Desc)))
		return E_FAIL;

	CShield::SHIELD_DESC		Shield_Desc{};
	Shield_Desc.pParentMatrix = m_PartObjects[TEXT("Part_Arm")]->Get_CombinedWorldMatrixPtr();
	Shield_Desc.pParentState = &m_iState;
	Shield_Desc.pSocketModel = static_pointer_cast<CModel>(m_PartObjects[TEXT("Part_Arm")]->Get_Component(TEXT("Com_Model")));
	Shield_Desc.pIsEquipped = &m_bShieldEquipped;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Shield"),
		TEXT("Part_Shield"), &Shield_Desc)))
		return E_FAIL;

	return S_OK;
}

bool_t CPlayer::Is_Loop_State(PLAYER_STATE eState)
{
	return Get_PlayerStateData(eState).isLoop;
}

bool_t CPlayer::Is_Interruptible_State(PLAYER_STATE eState)
{
	return Get_PlayerStateData(eState).isInterruptible;
}

CPlayer::PLAYER_STATE CPlayer::Get_NextState(PLAYER_STATE eState)
{
	return Get_PlayerStateData(eState).eNextState;
}

f32_t CPlayer::Get_CancelThreshold(PLAYER_STATE eState)
{
	return Get_PlayerStateData(eState).fCancelThreshold;
}

bool_t CPlayer::Is_Ladder_State(PLAYER_STATE eState)
{
	switch (eState)
	{
	case PLAYER_STATE::LADDER_DOWN_START:
	case PLAYER_STATE::LADDER_DOWN_1:
	case PLAYER_STATE::LADDER_DOWN_2:
	case PLAYER_STATE::LADDER_IDLE_1:
	case PLAYER_STATE::LADDER_IDLE_2:
	case PLAYER_STATE::LADDER_UP_1:
	case PLAYER_STATE::LADDER_UP_2:
	case PLAYER_STATE::LADDER_DOWN_END_1:
	case PLAYER_STATE::LADDER_DOWN_END_2:
	case PLAYER_STATE::LADDER_UP_END_1:
	case PLAYER_STATE::LADDER_UP_END_2:
	case PLAYER_STATE::LADDER_UP_START:
		return true;

	default:
		return false;
	}
}

bool_t CPlayer::Is_Locomotion_State(PLAYER_STATE eState)
{
	switch (eState)
	{
	case PLAYER_STATE::WALK_FORWARD:
	case PLAYER_STATE::WALK_BACKWARD:
	case PLAYER_STATE::WALK_LEFT:
	case PLAYER_STATE::WALK_RIGHT:
	case PLAYER_STATE::JOG_FORWARD:
	case PLAYER_STATE::JOG_BACKWARD:
	case PLAYER_STATE::JOG_LEFT:
	case PLAYER_STATE::JOG_RIGHT:
	case PLAYER_STATE::RUN_FORWARD:
		return true;

	default:
		return false;
	}
}

bool_t CPlayer::Is_Falling_State(PLAYER_STATE eState)
{
	switch (eState)
	{
	case PLAYER_STATE::FREEFALL:
	case PLAYER_STATE::FALL_ATTACK_READY:
	case PLAYER_STATE::FALL_ATTACK:
		return true;

	default:
		return false;
	}
}

bool_t CPlayer::Is_Bonfire_State(PLAYER_STATE eState)
{
	switch (eState)
	{
	case PLAYER_STATE::BONFIRE_IGNITE:
	case PLAYER_STATE::BONFIRE_SIT:
	case PLAYER_STATE::BONFIRE_IDLE:
	case PLAYER_STATE::BONFIRE_STAND:
		return true;

	default:
		return false;
	}
}

HRESULT CPlayer::Ready_Components()
{
	/* For.Com_Navigation */
	CNavigation::NAVIGATION_DESC			NaviDesc{};
	NaviDesc.iStartCellIndex = 400;
	NaviDesc.pTransformCom = m_pTransformCom;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Navigation"),
		TEXT("Com_Navigation"), m_pNavigationCom, &NaviDesc)))
		return E_FAIL;

	/* For. Com_Collider_OBB */
	CBounding_OBB::BOUNDING_OBB_DESC OBBDesc{};
	OBBDesc.vSize = float3_t(0.4f, 1.4f, 0.2f);
	OBBDesc.vCenter = float3_t(0.f, OBBDesc.vSize.y * 0.5f, 0.f);
	OBBDesc.vDegree = float3_t(0.f, 0.f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_OBB"),
		TEXT("Com_Collider_OBB"), m_pColliderCom, &OBBDesc)))
		return E_FAIL;

	/* For. Com_FallAttack_Collider_Sphere */
	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc{};
	SphereDesc.vCenter = float3_t(0.f, 0.5f, 0.f);
	SphereDesc.fRadius = 1.f;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_FallAttack_Collider_Sphere"), m_pFallAttackColliderCom, &SphereDesc)))
		return E_FAIL;

	/* For. Com_Guard_Collider_Sphere — 가드 중 몸통보다 앞(방패 위치)에서 공격을 받아내는 허트박스 */
	CBounding_Sphere::BOUNDING_SPHERE_DESC GuardSphereDesc{};
	GuardSphereDesc.vCenter = float3_t(0.f, 1.1f, 0.45f);
	GuardSphereDesc.fRadius = 0.45f;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Guard_Collider_Sphere"), m_pGuardColliderCom, &GuardSphereDesc)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CPlayer> CPlayer::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto	pInstance = unique_ptr<CPlayer>(new CPlayer(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created : CPlayer");

	return move(pInstance);
}

shared_ptr<CPrototype> CPlayer::Clone(void* pArg)
{
	auto	pInstance = shared_ptr<CPlayer>(new CPlayer(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CPlayer");

	return pInstance;
}