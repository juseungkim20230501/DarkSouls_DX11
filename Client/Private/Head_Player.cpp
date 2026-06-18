#include "Head_Player.h"
#include "GameInstance.h"

#include "Player.h"

CHead_Player::CHead_Player(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CPartObject{ pDevice, pContext }
{
}

CHead_Player::~CHead_Player()
{
}

HRESULT CHead_Player::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHead_Player::Initialize(void* pArg)
{
	auto	pDesc = static_cast<CHead_Player::HEAD_DESC*>(pArg);
	m_pParentState = pDesc->pParentState;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	/*m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(CGameInstance::Get().Random(1.f, 10), 1.f, CGameInstance::Get().Random(1.f, 10), 1.f));*/

	m_pModelCom->Set_RootMotionBone("HD_A_9500 Armature");
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(-9.f, 0.f, -10.f, 1.f));

	m_pModelCom->Set_Animation(0, true);

	return S_OK;
}

void CHead_Player::Priority_Update(f32_t fTimeDelta)
{
}

void CHead_Player::Update(f32_t fTimeDelta)
{
	vector_t vRootMotionDelta{};
	if (true == m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta))
		int a = 10;

	vector_t vPos = m_pTransformCom->Get_State(STATE::POSITION);
	m_pTransformCom->Set_State(STATE::POSITION, vPos + vRootMotionDelta);

	if (*m_pParentState & CPlayer::PLAYER_STATE::WALK_FORWARD)
		m_pModelCom->Set_Animation(0, true);
	if (*m_pParentState & CPlayer::PLAYER_STATE::WALK_BACKWARD)
		m_pModelCom->Set_Animation(1, true);
	if (*m_pParentState & CPlayer::PLAYER_STATE::WALK_LEFT)
		m_pModelCom->Set_Animation(2, true);
	if (*m_pParentState & CPlayer::PLAYER_STATE::WALK_RIGHT)
		m_pModelCom->Set_Animation(3, true);

	//if (*m_pParentState & CPlayer::PLAYER_STATE::IDLE)
	//	m_pModelCom->Set_Animation(3, true);
	//if (*m_pParentState & CPlayer::PLAYER_STATE::WALK)
	//	m_pModelCom->Set_Animation(4, true);

	__super::Update_CombinedWorldMatrix(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CHead_Player::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CHead_Player::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CHead_Player::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Head_Player"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CHead_Player::Bind_ShaderResources()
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

unique_ptr<CHead_Player> CHead_Player::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CHead_Player>(new CHead_Player(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created : CHead_Player");

	return move(pInstance);
}

shared_ptr<CPrototype> CHead_Player::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CHead_Player>(new CHead_Player(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CHead_Player");

	return pInstance;
}
