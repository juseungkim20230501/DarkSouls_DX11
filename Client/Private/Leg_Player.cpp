#include "Leg_Player.h"
#include "GameInstance.h"

#include "Player.h"

CLeg_Player::CLeg_Player(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CPartObject{ pDevice, pContext }
{
}

CLeg_Player::~CLeg_Player()
{
}

HRESULT CLeg_Player::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CLeg_Player::Initialize(void* pArg)
{
	auto	pDesc = static_cast<CLeg_Player::LEG_DESC*>(pArg);
	m_pParentState = pDesc->pParentState;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_pModelCom->Set_RootMotionBone("LG_M_9500 Armature");

	return S_OK;
}

void CLeg_Player::Priority_Update(f32_t fTimeDelta)
{
}

void CLeg_Player::Update(f32_t fTimeDelta)
{
	bool_t isLadderState = CPlayer::Is_Ladder_State(static_cast<CPlayer::PLAYER_STATE>(*m_pParentState));

	vector_t vRootMotionDelta{};
	vector_t vRootMotionRotationDelta = XMQuaternionIdentity();
	m_pModelCom->Play_Animation(fTimeDelta, &vRootMotionDelta, isLadderState ? &vRootMotionRotationDelta : nullptr);

	XMStoreFloat4(&m_vRootMotionDelta, vRootMotionDelta);
	XMStoreFloat4(&m_vRootMotionRotationDelta, vRootMotionRotationDelta);

	m_pModelCom->Set_Animation(*m_pParentState, CPlayer::Is_Loop_State(static_cast<CPlayer::PLAYER_STATE>(*m_pParentState)));

	__super::Update_CombinedWorldMatrix(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CLeg_Player::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

f32_t CLeg_Player::Get_Animation_Progress() const
{
	return m_pModelCom->Get_CurrentAnimProgress();
}

HRESULT CLeg_Player::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_NormalTexture", i, TEXTURE::NORMAL, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_SpecularTexture", i, TEXTURE::SPECULAR, 0)))
			m_pShaderCom->Bind_Texture("g_SpecularTexture", nullptr);

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CLeg_Player::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Leg_Player"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLeg_Player::Bind_ShaderResources()
{
	if (FAILED(__super::Bind_WorldMatrix(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CLeg_Player> CLeg_Player::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CLeg_Player>(new CLeg_Player(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created : CLeg_Player");

	return move(pInstance);
}

shared_ptr<CPrototype> CLeg_Player::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CLeg_Player>(new CLeg_Player(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CLeg_Player");

	return pInstance;
}
