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
	m_eWeaponID = pDesc->eWeaponID;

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

#ifdef _DEBUG
	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);
#endif // _DEBUG
}

HRESULT CWeapon::Render()
{
	CPlayer::PLAYER_STATE eState = static_cast<CPlayer::PLAYER_STATE>(*m_pParentState);
	if (CPlayer::PLAYER_STATE::POTION_HOLD == eState ||
		CPlayer::PLAYER_STATE::POTION_DRINK == eState ||
		CPlayer::PLAYER_STATE::POTION_PUT_AWAY == eState ||
		CPlayer::PLAYER_STATE::DOOR_OPEN_OUTWARD == eState ||
		CPlayer::PLAYER_STATE::DOOR_OPEN_HEAVY == eState ||
		CPlayer::Is_Ladder_State(eState) ||
		CPlayer::Is_Bonfire_State(eState))
		return S_OK;

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_NormalTexture", i, TEXTURE::NORMAL, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_SpecularTexture", i, TEXTURE::SPECULAR, 0)))
			m_pShaderCom->Bind_Texture("g_SpecularTexture", nullptr);

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CWeapon::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), Get_ModelPrototypeTag(m_eWeaponID),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For.Com_Collider_Sphere */
	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc = Get_ColliderDesc(m_eWeaponID);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider_Sphere"), m_pColliderCom, &SphereDesc)))
		return E_FAIL;

	return S_OK;
}

const wchar_t* CWeapon::Get_ModelPrototypeTag(ITEM_ID eWeaponID)
{
	switch (eWeaponID)
	{
	case ITEM_ID::DRAKE_SWORD:
		return TEXT("Prototype_Component_Model_Weapon_Drake_Sword");
	case ITEM_ID::STRAIGHT_SWORD_HILT:
	default:
		return TEXT("Prototype_Component_Model_Weapon_Straight_Sword_Hilt");
	}
}

CBounding_Sphere::BOUNDING_SPHERE_DESC CWeapon::Get_ColliderDesc(ITEM_ID eWeaponID)
{
	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc{};

	switch (eWeaponID)
	{
	case ITEM_ID::DRAKE_SWORD:
		SphereDesc.vCenter = float3_t(0.f, -0.53f, 0.f);
		SphereDesc.fRadius = 0.4f;
		break;
	case ITEM_ID::STRAIGHT_SWORD_HILT:
	default:
		SphereDesc.vCenter = float3_t(0.f, -0.33f, 0.f);
		SphereDesc.fRadius = 0.2f;
		break;
	}

	return SphereDesc;
}

HRESULT CWeapon::Change_Weapon(ITEM_ID eWeaponID)
{
	auto pModelComponent = dynamic_pointer_cast<CComponent>(
		CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::GAMEPLAY), Get_ModelPrototypeTag(eWeaponID), nullptr));
	if (!pModelComponent)
		return E_FAIL;

	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc = Get_ColliderDesc(eWeaponID);
	auto pColliderComponent = dynamic_pointer_cast<CComponent>(
		CGameInstance::Get().Clone_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"), &SphereDesc));
	if (!pColliderComponent)
		return E_FAIL;

	m_eWeaponID = eWeaponID;

	m_pModelCom = dynamic_pointer_cast<CModel>(pModelComponent);
	m_Components[TEXT("Com_Model")] = pModelComponent;

	m_pColliderCom = dynamic_pointer_cast<CCollider>(pColliderComponent);
	m_Components[TEXT("Com_Collider_Sphere")] = pColliderComponent;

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