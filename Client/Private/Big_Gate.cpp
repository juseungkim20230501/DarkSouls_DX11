#include "Big_Gate.h"

#include "GameInstance.h"
#include "Player.h"
#include "Asylum_Demon.h"

CBig_Gate::CBig_Gate(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject{ pDevice, pContext }
{
}

CBig_Gate::~CBig_Gate()
{
}

uint32_t CBig_Gate::Get_NumAnimations() const
{
	return m_pModelCom->Get_NumAnimations();
}

uint32_t CBig_Gate::Get_CurrentAnimIndex() const
{
	return m_pModelCom->Get_CurrentAnimIndex();
}

const char_t* CBig_Gate::Get_AnimationName(uint32_t iAnimIndex) const
{
	return m_pModelCom->Get_AnimationName(iAnimIndex);
}

void CBig_Gate::Set_AnimationIndex(uint32_t iAnimIndex)
{
	m_pModelCom->Set_Animation(iAnimIndex, true);
	m_isOpening = true;
}

HRESULT CBig_Gate::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBig_Gate::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_pModelCom->Set_RootMotionBone("o8541 Armature");

	if (pArg)
	{
		const BIGGATE_DESC* pDesc = static_cast<const BIGGATE_DESC*>(pArg);

		Apply_Transform(*pDesc);
	}

	m_pModelCom->Play_Animation(0.f);

	return S_OK;
}

void CBig_Gate::Open()
{
	if (m_isOpening)
		return;

	m_isOpening = true;
	m_pModelCom->Set_Animation(ETOUI(GATE_STATE::OPENING), false);

	CGameInstance::Get().Play_Sound(TEXT("Object_sm18_o8300door"), 0.5f);
}

void CBig_Gate::Close()
{
	if (!m_isOpening)
		return;

	m_isOpening = false;
	m_fCloseBlendElapsed = 0.f;
	m_pModelCom->Set_Animation(ETOUI(GATE_STATE::CLOSED_IDLE), true);
}

void CBig_Gate::Apply_Transform(const BIGGATE_DESC& desc)
{
	m_pTransformCom->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CBig_Gate::Priority_Update(f32_t fTimeDelta)
{
	if (!m_isOpening)
		CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
}

void CBig_Gate::Update(f32_t fTimeDelta)
{
	if (m_isOpening && Has_PlayerPassedThrough())
	{
		Close();

		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Boss")))
		{
			if (auto pBoss = dynamic_pointer_cast<CAsylum_Demon>(pObj))
				pBoss->Trigger_Appear();
		}
	}

	constexpr f32_t fCloseBlendDuration = 0.5f;

	if (m_isOpening)
		m_pModelCom->Play_Animation(fTimeDelta);
	else if (m_fCloseBlendElapsed >= 0.f && m_fCloseBlendElapsed < fCloseBlendDuration)
	{
		m_pModelCom->Play_Animation(fTimeDelta);
		m_fCloseBlendElapsed += fTimeDelta;
	}

	if (m_pModelCom->Get_CurrentAnimProgress() <= 0.f)
		m_pColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CBig_Gate::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

#ifdef _DEBUG
	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);
#endif // _DEBUG
}

HRESULT CBig_Gate::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	uint32_t		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (uint32_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_NormalTexture", i, TEXTURE::NORMAL, 0)))
			m_pShaderCom->Bind_Texture("g_NormalTexture", nullptr);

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

HRESULT CBig_Gate::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8541"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Collider_AABB */
	CBounding_AABB::BOUNDING_AABB_DESC AABBDesc{};
	AABBDesc.vSize = float3_t(1.5f, 5.f, 0.2f);
	AABBDesc.vCenter = float3_t(0.f, AABBDesc.vSize.y * 0.5f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider_AABB"), m_pColliderCom, &AABBDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBig_Gate::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

bool_t CBig_Gate::Has_PlayerPassedThrough() const
{
	constexpr f32_t fPassThroughWidth    = 1.f;
	constexpr f32_t fPassThroughDistance = 5.f;

	vector_t vGatePos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vRight   = XMVector3Normalize(m_pTransformCom->Get_State(STATE::RIGHT));
	vector_t vLook    = XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK));

	for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player")))
	{
		vector_t vToPlayer = pObj->Get_Transform()->Get_State(STATE::POSITION) - vGatePos;

		f32_t fLocalRight = XMVectorGetX(XMVector3Dot(vToPlayer, vRight));
		f32_t fLocalLook  = XMVectorGetX(XMVector3Dot(vToPlayer, vLook));

		if (fabsf(fLocalRight) <= fPassThroughWidth && fLocalLook * m_fEntrySide <= -fPassThroughDistance)
			return true;
	}

	return false;
}

void CBig_Gate::Interact(CPlayer& player)
{
	if (!m_isOpening)
	{
		vector_t vToPlayer = player.Get_Transform()->Get_State(STATE::POSITION) - m_pTransformCom->Get_State(STATE::POSITION);
		vector_t vLook     = XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK));

		m_fEntrySide = (XMVectorGetX(XMVector3Dot(vToPlayer, vLook)) >= 0.f) ? 1.f : -1.f;
	}

	player.Enter_Gate(static_pointer_cast<CBig_Gate>(shared_from_this()), CPlayer::PLAYER_STATE::DOOR_OPEN_HEAVY);
}

unique_ptr<CBig_Gate> CBig_Gate::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CBig_Gate>(new CBig_Gate(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CBig_Gate");

	return move(pInstance);
}

shared_ptr<CPrototype> CBig_Gate::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CBig_Gate>(new CBig_Gate(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CBig_Gate");

	return pInstance;
}