#include "Camera_Player.h"

CCamera_Player::CCamera_Player(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CCamera { pDevice, pContext }
{
}

CCamera_Player::~CCamera_Player()
{
}

HRESULT CCamera_Player::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCamera_Player::Initialize(void* pArg)
{
	auto pDesc = static_cast<CAMERA_PLAYER_DESC*>(pArg);

	m_fMouseSensor = pDesc->fMouseSensor;
	m_pPlayerWorldMatrix = pDesc->pPlayerWorldMatrix;
	m_fDistance = pDesc->fDistance;
	m_fHeight = pDesc->fHeight;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

void CCamera_Player::Priority_Update(f32_t fTimeDelta)
{
}

void CCamera_Player::Update(f32_t fTimeDelta)
{
	int32_t iMouseMove{};

	if (iMouseMove = CGameInstance::Get().Get_DIMouseMove(DIMM::X))
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), m_fMouseSensor * iMouseMove * fTimeDelta);

	if (iMouseMove = CGameInstance::Get().Get_DIMouseMove(DIMM::Y))
		m_pTransformCom->Turn(m_pTransformCom->Get_State(STATE::RIGHT), m_fMouseSensor * iMouseMove * fTimeDelta);

	vector_t vPivot = XMLoadFloat4x4(m_pPlayerWorldMatrix).r[ETOUI(STATE::POSITION)] + XMVectorSet(0.f, m_fHeight, 0.f, 0.f);
	vector_t vLook = XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK));

	m_pTransformCom->Set_State(STATE::POSITION, vPivot - vLook * m_fDistance);

	__super::Update_PipeLine();
}

void CCamera_Player::Late_Update(f32_t fTimeDelta)
{
}

HRESULT CCamera_Player::Render()
{
	return S_OK;
}

unique_ptr<CCamera_Player> CCamera_Player::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CCamera_Player>(new CCamera_Player(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created : CCamera_Player");

	return move(pInstance);
}

shared_ptr<CPrototype> CCamera_Player::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CCamera_Player>(new CCamera_Player(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CCamera_Player");

	return pInstance;
}
