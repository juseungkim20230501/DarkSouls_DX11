#include "Camera_Player.h"

#include "GameInstance.h"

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
	m_pLockOnPoint = pDesc->pLockOnPoint;
	m_fDistance = pDesc->fDistance;
	m_fHeight = pDesc->fHeight;
	m_fRotationPerSec = XMConvertToRadians(pDesc->fRotationPerSec);
	m_pCollisionCom = pDesc->pCollisionCom;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	vector_t vLook = XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK));
	m_fYaw   = atan2f(XMVectorGetX(vLook), XMVectorGetZ(vLook));
	m_fPitch = -asinf(XMVectorGetY(vLook));

	m_fCurDistance        = m_fDistance;
	m_fCurPitchLimitDown  = XMConvertToRadians(45.f);
	m_fCurHeight          = m_fHeight;

	return S_OK;
}

void CCamera_Player::Set_ZoneOverride(f32_t fDistance, f32_t fPitchLimitDown)
{
	m_isZoneOverrideActive        = true;
	m_fZoneOverrideDistance       = fDistance;
	m_fZoneOverridePitchLimitDown = fPitchLimitDown;
}

void CCamera_Player::Priority_Update(f32_t fTimeDelta)
{
}

void CCamera_Player::Update(f32_t fTimeDelta)
{
	constexpr f32_t fLockOnHeightOffset = 0.3f;
	constexpr f32_t fHeightBlendSpeed   = 5.f;

	bool_t isLockOn = m_pLockOnPoint && m_pLockOnPoint->w > 0.f;

	f32_t fTargetHeight = m_fHeight + (isLockOn ? fLockOnHeightOffset : 0.f);
	f32_t fHeightLerp   = min(1.f, fHeightBlendSpeed * fTimeDelta);
	m_fCurHeight += (fTargetHeight - m_fCurHeight) * fHeightLerp;

	vector_t vPivot = XMLoadFloat4x4(m_pPlayerWorldMatrix).r[ETOUI(STATE::POSITION)] + XMVectorSet(0.f, m_fCurHeight, 0.f, 0.f);

	if (isLockOn)
	{
		constexpr f32_t fLockOnFollowSpeed = 8.f;

		vector_t vDir = XMVector3Normalize(XMLoadFloat4(m_pLockOnPoint) - vPivot);

		f32_t fTargetYaw   = atan2f(XMVectorGetX(vDir), XMVectorGetZ(vDir));
		f32_t fTargetPitch = -asinf(XMVectorGetY(vDir));

		f32_t fYawDiff = fTargetYaw - m_fYaw;
		while (fYawDiff >  XM_PI) fYawDiff -= XM_2PI;
		while (fYawDiff < -XM_PI) fYawDiff += XM_2PI;

		f32_t fLerp = min(1.f, fLockOnFollowSpeed * fTimeDelta);
		m_fYaw   += fYawDiff * fLerp;
		m_fPitch += (fTargetPitch - m_fPitch) * fLerp;

		if (m_fYaw >  XM_PI) m_fYaw -= XM_2PI;
		if (m_fYaw < -XM_PI) m_fYaw += XM_2PI;
	}
	else if (CGameInstance::Get().Is_CursorLocked())
	{
		if (int32_t iMouseX = CGameInstance::Get().Get_DIMouseMove(DIMM::X))
			m_fYaw += m_fRotationPerSec * m_fMouseSensor * iMouseX * fTimeDelta;

		if (int32_t iMouseY = CGameInstance::Get().Get_DIMouseMove(DIMM::Y))
			m_fPitch += m_fRotationPerSec * m_fMouseSensor * iMouseY * fTimeDelta;
	}

	constexpr f32_t fPitchLimitUp = XMConvertToRadians(20.f);

	constexpr f32_t fZoneBlendSpeed = 3.f;
	f32_t fTargetDistance       = m_isZoneOverrideActive ? m_fZoneOverrideDistance      : m_fDistance;
	f32_t fTargetPitchLimitDown = m_isZoneOverrideActive ? m_fZoneOverridePitchLimitDown : XMConvertToRadians(45.f);

	f32_t fZoneLerp = min(1.f, fZoneBlendSpeed * fTimeDelta);
	m_fCurDistance       += (fTargetDistance - m_fCurDistance) * fZoneLerp;
	m_fCurPitchLimitDown += (fTargetPitchLimitDown - m_fCurPitchLimitDown) * fZoneLerp;

	m_isZoneOverrideActive = false;

	if (m_fPitch >  m_fCurPitchLimitDown) m_fPitch =  m_fCurPitchLimitDown;
	if (m_fPitch < -fPitchLimitUp)        m_fPitch = -fPitchLimitUp;

	matrix_t mRot = XMMatrixRotationX(m_fPitch) * XMMatrixRotationY(m_fYaw);
	m_pTransformCom->Set_State(STATE::RIGHT, mRot.r[0]);
	m_pTransformCom->Set_State(STATE::UP,    mRot.r[1]);
	m_pTransformCom->Set_State(STATE::LOOK,  mRot.r[2]);

	vector_t vLook  = XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK));

	f32_t fCamDistance = m_fCurDistance;

	if (m_pCollisionCom)
	{
		f32_t fHitDistance = {};
		if (m_pCollisionCom->Raycast(vPivot, -vLook, m_fCurDistance, &fHitDistance))
			fCamDistance = fHitDistance - 0.1f;
	}

	fCamDistance = max(fCamDistance, 0.1f);

	m_pTransformCom->Set_State(STATE::POSITION, vPivot - vLook * fCamDistance);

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
