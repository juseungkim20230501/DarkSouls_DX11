#include "Weapon.h"
#include "GameInstance.h"

#include "Player.h"

CWeapon::CWeapon(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CPartObject{ pDevice, pContext }
{
}

CWeapon::~CWeapon()
{
}

HRESULT CWeapon::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CWeapon::Initialize(void* pArg)
{
	auto	pDesc = static_cast<CWeapon::WEAPON_DESC*>(pArg);
	m_pParentState = pDesc->pParentState;
	m_pSocketModelCom = pDesc->pSocketModel;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_pTransformCom->Rotation(XMVectorSet(1.f, 0.f, 0.f, 0.f), 270.f);

	return S_OK;
}

void CWeapon::Priority_Update(f32_t fTimeDelta)
{
}

void CWeapon::Update(f32_t fTimeDelta)
{
	matrix_t		SocketMatrix = m_pSocketModelCom->Get_BoneMatrix("R_Weapon");

	for (uint32_t i = 0; i < 3; i++)
	{
		SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);
	}

	matrix_t ChildMatrix = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * SocketMatrix;

	__super::Update_CombinedWorldMatrix(ChildMatrix);

	m_pColliderCom->Update(XMLoadFloat4x4(&m_CombinedWorldMatrix));
}

void CWeapon::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CWeapon::Render()
{
	CPlayer::PLAYER_STATE eState = static_cast<CPlayer::PLAYER_STATE>(*m_pParentState);
	if (CPlayer::PLAYER_STATE::POTION_HOLD == eState ||
		CPlayer::PLAYER_STATE::POTION_DRINK == eState ||
		CPlayer::PLAYER_STATE::POTION_PUT_AWAY == eState ||
		CPlayer::PLAYER_STATE::LADDER_DOWN_START == eState ||
		CPlayer::PLAYER_STATE::LADDER_DOWN_1 == eState ||
		CPlayer::PLAYER_STATE::LADDER_DOWN_2 == eState ||
		CPlayer::PLAYER_STATE::LADDER_IDLE_1 == eState ||
		CPlayer::PLAYER_STATE::LADDER_IDLE_2 == eState ||
		CPlayer::PLAYER_STATE::LADDER_DOWN_END == eState ||
		CPlayer::PLAYER_STATE::LADDER_UP_1 == eState ||
		CPlayer::PLAYER_STATE::LADDER_UP_2 == eState ||
		CPlayer::PLAYER_STATE::LADDER_UP_END_1 == eState ||
		CPlayer::PLAYER_STATE::LADDER_UP_END_2 == eState)
		return S_OK;

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

#ifdef _DEBUG
	m_pColliderCom->Render();
#endif // _DEBUG

	return S_OK;
}

HRESULT CWeapon::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	//if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Weapon_Straight_Sword_Hilt"),
	//	TEXT("Com_Model"), m_pModelCom)))
	//	return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Weapon_Drake_Sword"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Collider_OBB */
	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc{};
	SphereDesc.vCenter = float3_t(0.f, -0.73f, 0.f);
	SphereDesc.fRadius = 0.2f;

	/* For.Com_Collider_Sphere */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider_Sphere"), m_pColliderCom, &SphereDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CWeapon::Bind_ShaderResources()
{
	if (FAILED(__super::Bind_WorldMatrix(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_CamPosition(m_pShaderCom, "g_vCamPosition")))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CWeapon> CWeapon::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto	pInstance = unique_ptr<CWeapon>(new CWeapon(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created : CWeapon");

	return move(pInstance);
}

shared_ptr<CPrototype> CWeapon::Clone(void* pArg)
{
	auto	pInstance = shared_ptr<CWeapon>(new CWeapon(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CWeapon");

	return pInstance;
}