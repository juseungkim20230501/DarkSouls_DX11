#include "Player.h"

#include "Body_Player.h"
#include "Head_Player.h"
#include "Arm_Player.h"
#include "Leg_Player.h"

#include "Weapon.h"
#include "Shield.h"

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
}

void CPlayer::Update(f32_t fTimeDelta)
{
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
	else if (false == isCancelLocked && (CGameInstance::Get().Get_DIKeyState(DIK_S) & 0x80))
	{
		m_iState = ETOUI(PLAYER_STATE::TURN_LEFT_180);
	}
	else if (false == isCancelLocked && (CGameInstance::Get().Get_DIKeyState(DIK_A) & 0x80))
	{
		m_iState = ETOUI(PLAYER_STATE::TURN_LEFT_90);
	}
	else if (false == isCancelLocked && (CGameInstance::Get().Get_DIKeyState(DIK_D) & 0x80))
	{
		m_iState = ETOUI(PLAYER_STATE::TURN_RIGHT_90);
	}
	else if (false == isCancelLocked && (CGameInstance::Get().Get_DIKeyState(DIK_W) & 0x80))
	{
		m_iState = isSpaceHeldLong ? ETOUI(PLAYER_STATE::RUN_FORWARD) : ETOUI(PLAYER_STATE::JOG_FORWARD);

		vector_t	vCamLook = XMLoadFloat4x4(CGameInstance::Get().Get_InverseTransform(D3DTS::VIEW)).r[ETOUI(STATE::LOOK)];
		vCamLook = XMVector3Normalize(XMVectorSetY(vCamLook, 0.f));

		vector_t	vPlayerLook = XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK));
		vector_t	vPlayerRight = XMVector3Normalize(m_pTransformCom->Get_State(STATE::RIGHT));

		f32_t	fForwardDot = XMVectorGetX(XMVector3Dot(vPlayerLook, vCamLook));
		f32_t	fSideDot = XMVectorGetX(XMVector3Dot(vCamLook, vPlayerRight));

		if (fForwardDot < 0.999f)
			m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), (0.f <= fSideDot) ? fTimeDelta : -fTimeDelta);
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

	switch (static_cast<PLAYER_STATE>(m_iState))
	{
	case PLAYER_STATE::TURN_LEFT_90:
	case PLAYER_STATE::TURN_LEFT_180:
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), -fTimeDelta);
		break;

	case PLAYER_STATE::TURN_RIGHT_90:
	case PLAYER_STATE::TURN_RIGHT_180:
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta);
		break;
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

	auto	pLeg = static_cast<CLeg_Player*>(Find_PartObject(TEXT("Part_Leg")));

	vector_t vWorldRootMotionDelta = XMVector3TransformNormal(pLeg->Get_RootMotionDelta(), XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vMoveDelta2D = XMVectorSetY(vWorldRootMotionDelta, 0.f);
	f32_t fMoveDistance = XMVectorGetX(XMVector3Length(vMoveDelta2D));

	if (fMoveDistance < 0.0001f)
	{
		vector_t vGroundCheckOrigin = vPos + XMVectorSet(0.f, fStepHeight, 0.f, 0.f);
		f32_t fGroundHitDistance = {};
		if (false == m_pCollisionCom->Raycast(vGroundCheckOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), 2.f * fStepHeight + 0.01f, &fGroundHitDistance))
		{
			m_iState = ETOUI(PLAYER_STATE::FREEFALL);
			m_fFallSpeed = 0.f;
			m_fFallStartHeight = XMVectorGetY(vPos);
		}
		return;
	}

	vector_t vMoveDir = XMVector3Normalize(vMoveDelta2D);
	vector_t vWallCheckOrigin = vPos + XMVectorSet(0.f, fWallCheckHeight, 0.f, 0.f);
	f32_t fWallHitDistance = {};

	if (m_pCollisionCom->Raycast(vWallCheckOrigin, vMoveDir, fMoveDistance + 0.3f, &fWallHitDistance))
		return;

	vector_t vNewPos = vPos + vMoveDelta2D;
	vector_t vGroundCheckOrigin = vNewPos + XMVectorSet(0.f, fStepHeight, 0.f, 0.f);
	f32_t fGroundHitDistance = {};

	if (false == m_pCollisionCom->Raycast(vGroundCheckOrigin, XMVectorSet(0.f, -1.f, 0.f, 0.f), fMaxFallCheckDistance, &fGroundHitDistance))
		return;

	if (fGroundHitDistance <= 2.f * fStepHeight)
	{
		vector_t vGroundPos = vGroundCheckOrigin - XMVectorSet(0.f, fGroundHitDistance, 0.f, 0.f);
		m_pTransformCom->Set_State(STATE::POSITION, vGroundPos);
	}
	else
	{
		m_pTransformCom->Set_State(STATE::POSITION, vNewPos);
		m_iState = ETOUI(PLAYER_STATE::FREEFALL);
		m_fFallSpeed = 0.f;
		m_fFallStartHeight = XMVectorGetY(vNewPos);
	}
}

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
	switch (eState)
	{
	case PLAYER_STATE::ATTACK_1:
	case PLAYER_STATE::ATTACK_2:
	case PLAYER_STATE::SHIELD_UP:
	case PLAYER_STATE::PARRY:
	case PLAYER_STATE::BACKSTEP:
	case PLAYER_STATE::ROLL_FORWARD:
		return false;

	default:
		return true;
	}
}

bool_t CPlayer::Is_Interruptible_State(PLAYER_STATE eState)
{
	switch (eState)
	{
	case PLAYER_STATE::SHIELD_UP:
		return true;

	default:
		return false;
	}
}

CPlayer::PLAYER_STATE CPlayer::Get_NextState(PLAYER_STATE eState)
{
	switch (eState)
	{
	default:
		return PLAYER_STATE::IDLE;
	}
}

f32_t CPlayer::Get_CancelThreshold(PLAYER_STATE eState)
{
	switch (eState)
	{
	case PLAYER_STATE::ATTACK_1:
	case PLAYER_STATE::ATTACK_2:
		return 0.2f;

	case PLAYER_STATE::BACKSTEP:
	case PLAYER_STATE::ROLL_FORWARD:
		return 0.6f;

	default:
		return 0.5f;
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