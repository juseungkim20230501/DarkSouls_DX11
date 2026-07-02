#include "Player.h"

#include "Body_Player.h"
#include "Head_Player.h"
#include "Arm_Player.h"
#include "Leg_Player.h"

#include "Weapon.h"
#include "Shield.h"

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
		{ CPlayer::PLAYER_STATE::SHIELD_UP,       { false, true,  0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::PARRY,           { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::BACKSTEP,        { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::ROLL_FORWARD,    { false, false, 0.5f,  CPlayer::PLAYER_STATE::IDLE } },
		{ CPlayer::PLAYER_STATE::POTION_HOLD,     { false, false, 1.f,   CPlayer::PLAYER_STATE::POTION_DRINK } },
		{ CPlayer::PLAYER_STATE::POTION_DRINK,    { false, false, 1.f,   CPlayer::PLAYER_STATE::POTION_PUT_AWAY } },
		{ CPlayer::PLAYER_STATE::POTION_PUT_AWAY, { false, false, 1.f,   CPlayer::PLAYER_STATE::IDLE } },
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

	return S_OK;
}

void CPlayer::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

	CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius());
}

void CPlayer::Update(f32_t fTimeDelta)
{
#ifdef _DEBUG
	Update_Debug();
#endif

	Update_State(fTimeDelta);

	__super::Update(fTimeDelta);

	if (ETOUI(PLAYER_STATE::FREEFALL) == m_iState)
		Update_Freefall(fTimeDelta);
	else
		Update_Walk(fTimeDelta);

	m_pColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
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

	bool_t	isRDown = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_R) & 0x80);
	bool_t	isRPressed = isRDown && false == m_isPrevRDown;
	m_isPrevRDown = isRDown;

	constexpr f32_t	fSpaceTapThreshold = 0.2f; /* 이보다 짧게 누르면 탭(구르기), 길게 누르고 있으면 홀드(달리기) */
	bool_t	isSpaceDown = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_SPACE) & 0x80);
	bool_t	isSpaceReleased = false == isSpaceDown && m_isPrevSpaceDown;
	bool_t	isSpaceTap = isSpaceReleased && m_fSpaceHeldTime < fSpaceTapThreshold;
	bool_t	isSpaceHeldLong = isSpaceDown && m_fSpaceHeldTime >= fSpaceTapThreshold;

	m_fSpaceHeldTime = isSpaceDown ? (m_fSpaceHeldTime + fTimeDelta) : 0.f;
	m_isPrevSpaceDown = isSpaceDown;

	bool_t	isMustFinish = false == Is_Loop_State(static_cast<PLAYER_STATE>(m_iState)) && false == Is_Interruptible_State(static_cast<PLAYER_STATE>(m_iState));
	f32_t	fAnimProgress = pLeg->Get_Animation_Progress();
	f32_t	fCancelThreshold = Get_CancelThreshold(static_cast<PLAYER_STATE>(m_iState));

	bool_t	isCancelLocked = isMustFinish && fAnimProgress < fCancelThreshold;	/* 새 입력을 막을지(캔슬 윈도우 전) */
	bool_t	isStillPlaying = isMustFinish && fAnimProgress < 1.f;				/* 입력이 없을 때 자동 전환을 막을지(완전히 끝나기 전) */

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

	if (ETOUI(PLAYER_STATE::FREEFALL) == m_iState)
	{
		/* 낙하 중에는 입력으로 상태 전환 금지 — 착지는 Update_Freefall에서만 처리 */
	}
	else if (isLBPressed && false == isCancelLocked)
	{
		m_iState = (ETOUI(PLAYER_STATE::ATTACK_1) == m_iState) ? ETOUI(PLAYER_STATE::ATTACK_2) : ETOUI(PLAYER_STATE::ATTACK_1);
	}
	else if (isShiftPressed && ETOUI(PLAYER_STATE::SHIELD_UP) == m_iState)
	{
		m_iState = ETOUI(PLAYER_STATE::PARRY);
	}
	else if (isSpaceTap && ETOUI(PLAYER_STATE::IDLE) == m_iState)
	{
		m_iState = ETOUI(PLAYER_STATE::BACKSTEP);
	}
	else if (isSpaceTap && (ETOUI(PLAYER_STATE::WALK_FORWARD) == m_iState || ETOUI(PLAYER_STATE::JOG_FORWARD) == m_iState || ETOUI(PLAYER_STATE::RUN_FORWARD) == m_iState))
	{
		m_iState = ETOUI(PLAYER_STATE::ROLL_FORWARD);
	}
	else if (false == isCancelLocked && (CGameInstance::Get().Get_DIMouseState(DIM::RB) & 0x80))
	{
		m_iState = ETOUI(PLAYER_STATE::SHIELD_UP);
	}
	else if (isRPressed && ETOUI(PLAYER_STATE::IDLE) == m_iState)
	{
		m_iState = ETOUI(PLAYER_STATE::POTION_HOLD);
	}
	else if (bHasMovInput)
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
	}
	else if (isStillPlaying)
	{
	}
	else if (false == Is_Loop_State(static_cast<PLAYER_STATE>(m_iState)))
	{
		m_iState = ETOUI(Get_NextState(static_cast<PLAYER_STATE>(m_iState)));
	}
	else
	{
		m_iState = ETOUI(PLAYER_STATE::IDLE);
	}
}

void CPlayer::Update_Freefall(f32_t fTimeDelta)
{
	constexpr f32_t fGravity = 20.f;
	constexpr f32_t fLandingSkin = 0.05f;	/* 낙하 시작 직후 같은 표면에 다시 닿아 즉시 착지로 오판되는 것 방지 */

	m_fFallSpeed += fGravity * fTimeDelta;

	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	f32_t fStepDistance = m_fFallSpeed * fTimeDelta;

	f32_t fHitDistance = {};

	if (m_pCollisionCom->Raycast(vPos, XMVectorSet(0.f, -1.f, 0.f, 0.f), fStepDistance, &fHitDistance) && fLandingSkin < fHitDistance)
	{
		vector_t vLandPos = vPos - XMVectorSet(0.f, fHitDistance, 0.f, 0.f);
		m_pTransformCom->Set_State(STATE::POSITION, vLandPos);

		f32_t fFallDistance = m_fFallStartHeight - XMVectorGetY(vLandPos);
		m_iState = (6.f < fFallDistance) ? ETOUI(PLAYER_STATE::LAND_HIGH)
			: (3.f < fFallDistance) ? ETOUI(PLAYER_STATE::LAND_MID)
			: ETOUI(PLAYER_STATE::LAND_LOW);

		m_fFallSpeed = 0.f;
	}
	else
	{
		m_pTransformCom->Set_State(STATE::POSITION, vPos - XMVectorSet(0.f, fStepDistance, 0.f, 0.f));
	}
}

void CPlayer::Update_Walk(f32_t fTimeDelta)
{
	constexpr f32_t fStepHeight = 0.5f;			/* 이 높이차까지는 계단/경사로 보고 스냅, 넘으면 낙하 */
	constexpr f32_t fMaxFallCheckDistance = 50.f;	/* 절벽에서 떨어지기 전, 아래에 바닥이 있는지 미리 확인하는 최대 거리 */
	constexpr f32_t fWallCheckHeight = 0.5f;		/* 계단 리저 높이보다 충분히 위(허리)에서 검사 — 낮게 잡으면 계단도 벽으로 오인 */
	constexpr f32_t fWallCheckHeightHigh = 2.f;	/* 머리 위쪽 — 계단은 이 높이엔 아무것도 없어서 여기서 안 막힘. 허리 높이만으로 판단하면 margin을 넉넉히 잡을 때 먼 계단 단까지 닿아 벽으로 오인함 */
	constexpr f32_t fWallStopMargin = 0.5f;		/* 벽에서 멈추는 여유거리 — 무기 클리핑은 허용하되(원작도 그럼) 팔다리가 벽을 뚫지 않을 정도로 확보 */
	constexpr f32_t fHalfShoulderWidth = 0.25f;	/* 중심선 레이 하나만 쏘면 벽에 비스듬히 붙을 때(벽이 이동방향과 거의 나란할 때) 어깨 쪽이 못 걸리고 파묻힘 — 좌우 어깨 위치에서도 같이 검사 */

	auto	pLeg = static_cast<CLeg_Player*>(Find_PartObject(TEXT("Part_Leg")));

	vector_t vWorldRootMotionDelta = XMVector3TransformNormal(pLeg->Get_RootMotionDelta(), XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vMoveDelta2D = XMVectorSetY(vWorldRootMotionDelta, 0.f);
	f32_t fMoveDistance = XMVectorGetX(XMVector3Length(vMoveDelta2D));

	// Havok 캡슐 근사 멀티 프로브(5점) — 정지/이동 공유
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
#ifdef _DEBUG
			wchar_t buf[256];
			swprintf_s(buf, L"[FREEFALL-A] 정지 중 지면 미감지 | pos=(%.2f, %.2f, %.2f)\n",
				XMVectorGetX(vPos), XMVectorGetY(vPos), XMVectorGetZ(vPos));
			OutputDebugStringW(buf);
#endif
		}
		return;
	}

	/* 이동 방향(또는 부분 성분)이 벽/오브젝트에 막히는지 검사 */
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

		return CGameInstance::Get().Check_Collision(m_pTransformCom, vPos + vDelta, m_pColliderCom->Get_HorizontalRadius());
	};

	/* 완전히 막히면 그냥 멈추지 않고, 막히지 않은 축 성분만 살려서 미끄러지듯 이동 */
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

	if (XMVectorGetX(XMVector3LengthSq(vSlideDelta)) < 0.0001f)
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
#ifdef _DEBUG
	wchar_t buf[256];
	swprintf_s(buf, L"[FREEFALL-B] 이동 후 절벽 감지 | prev=(%.2f, %.2f, %.2f) -> new=(%.2f, %.2f, %.2f) groundDist=%.2f\n",
		XMVectorGetX(vPos), XMVectorGetY(vPos), XMVectorGetZ(vPos),
		XMVectorGetX(vNewPos), XMVectorGetY(vNewPos), XMVectorGetZ(vNewPos),
		fFarDist);
	OutputDebugStringW(buf);
#endif
}

#ifdef _DEBUG
void CPlayer::Update_Debug()
{
	bool_t	isESCDown = 0 != (CGameInstance::Get().Get_DIKeyState(DIK_ESCAPE) & 0x80);
	bool_t	isESCPressed = isESCDown && false == m_isPrevESCDown;
	m_isPrevESCDown = isESCDown;

	if (isESCPressed)
	{
		m_isCursorLocked = !m_isCursorLocked;
		CGameInstance::Get().Set_CursorLock(m_isCursorLocked);
	}
}
#endif

void CPlayer::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CPlayer::Render()
{
#ifdef _DEBUG
	//m_pNavigationCom->Render();
	m_pCollisionCom->Render();
	m_pColliderCom->Render();
#endif // _DEBUG

	return S_OK;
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

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Weapon"),
		TEXT("Part_Weapon"), &Weapon_Desc)))
		return E_FAIL;

	CShield::SHIELD_DESC		Shield_Desc{};
	Shield_Desc.pParentMatrix = m_PartObjects[TEXT("Part_Arm")]->Get_CombinedWorldMatrixPtr();
	Shield_Desc.pParentState = &m_iState;
	Shield_Desc.pSocketModel = static_pointer_cast<CModel>(m_PartObjects[TEXT("Part_Arm")]->Get_Component(TEXT("Com_Model")));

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