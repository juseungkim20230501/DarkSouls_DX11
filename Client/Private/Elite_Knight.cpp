#include "Elite_Knight.h"
#include "GameInstance.h"

#include "Body_Player.h"
#include "Head_Player.h"
#include "Arm_Player.h"
#include "Leg_Player.h"

#include "Player.h"

CElite_Knight::CElite_Knight(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CElite_Knight::~CElite_Knight()
{
}

HRESULT CElite_Knight::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CElite_Knight::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (FAILED(Ready_PartObjects()))
		return E_FAIL;

	if (pArg)
	{
		const ELITEKNIGHT_DESC* pDesc = static_cast<const ELITEKNIGHT_DESC*>(pArg);

		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	m_iState = ETOUI(CPlayer::PLAYER_STATE::NPC_KNIGHT_IDLE);

	return S_OK;
}

void CElite_Knight::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

	CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
}

void CElite_Knight::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CElite_Knight::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

#ifdef _DEBUG
	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);
#endif // _DEBUG
}

HRESULT CElite_Knight::Render()
{
	return S_OK;
}

HRESULT CElite_Knight::Ready_PartObjects()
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

	return S_OK;
}

HRESULT CElite_Knight::Ready_Components()
{
	/* For. Com_Collider_AABB */
	CBounding_AABB::BOUNDING_AABB_DESC AABBDesc{};
	AABBDesc.vSize = float3_t(1.8f, 0.5f, 0.5f);
	AABBDesc.vCenter = float3_t(0.f, AABBDesc.vSize.y * 0.5f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider_AABB"), m_pColliderCom, &AABBDesc)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CElite_Knight> CElite_Knight::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CElite_Knight>(new CElite_Knight(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CElite_Knight");

	return move(pInstance);
}

shared_ptr<CPrototype> CElite_Knight::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CElite_Knight>(new CElite_Knight(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CElite_Knight");

	return pInstance;
}
