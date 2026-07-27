#include "Shutter_Gate.h"

#include "GameInstance.h"
#include "Asylum_Demon.h"

CShutter_Gate::CShutter_Gate(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext}
{
}

CShutter_Gate::~CShutter_Gate()
{
}

uint32_t CShutter_Gate::Get_NumAnimations() const
{
	return m_pModelCom->Get_NumAnimations();
}

uint32_t CShutter_Gate::Get_CurrentAnimIndex() const
{
	return m_pModelCom->Get_CurrentAnimIndex();
}

const char_t* CShutter_Gate::Get_AnimationName(uint32_t iAnimIndex) const
{
	return m_pModelCom->Get_AnimationName(iAnimIndex);
}

void CShutter_Gate::Set_AnimationIndex(uint32_t iAnimIndex)
{
	m_pModelCom->Set_Animation(iAnimIndex, true);
}

HRESULT CShutter_Gate::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CShutter_Gate::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_pModelCom->Set_RootMotionBone("o8542 Armature");

	if (pArg)
	{
		const SHUTTERGATE_DESC* pDesc = static_cast<const SHUTTERGATE_DESC*>(pArg);

		Apply_Transform(*pDesc);
	}

	m_pModelCom->Set_Animation(ETOUI(GATE_STATE::OPEN_IDLE), false);
	m_pModelCom->Play_Animation(0.f);

	return S_OK;
}

void CShutter_Gate::Priority_Update(f32_t fTimeDelta)
{
	if (GATE_STATE::CLOSED_IDLE == m_eGateState)
		CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
}

void CShutter_Gate::Update(f32_t fTimeDelta)
{
	if (CGameInstance::Get().Get_DIKeyState(DIK_3) & 0x80)
		Close();

	if (CGameInstance::Get().Get_DIKeyState(DIK_4) & 0x80)
		Open();

	if (GATE_STATE::OPEN_IDLE == m_eGateState && Is_PlayerInTriggerZone())
	{
		Close();

		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Boss")))
		{
			if (auto pBoss = dynamic_pointer_cast<CAsylum_Demon>(pObj))
				pBoss->Trigger_LookUp();
		}
	}

	switch (m_eGateState)
	{
	case GATE_STATE::OPENING:
		if (m_pModelCom->Play_Animation(fTimeDelta))
		{
			m_eGateState = GATE_STATE::OPEN_IDLE;
			m_pModelCom->Set_Animation(ETOUI(GATE_STATE::OPEN_IDLE), false);
			m_pModelCom->Play_Animation(0.f);
		}
		break;

	case GATE_STATE::CLOSING:
		if (m_pModelCom->Play_Animation(fTimeDelta))
		{
			m_eGateState = GATE_STATE::CLOSED_IDLE;
			m_pModelCom->Set_Animation(ETOUI(GATE_STATE::CLOSED_IDLE), false);
			m_pModelCom->Play_Animation(0.f);
		}
		break;

	default:
		break;
	}

	if (m_pModelCom->Get_CurrentAnimProgress() <= 0.f)
		m_pColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CShutter_Gate::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

#ifdef _DEBUG
	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);
#endif // _DEBUG

}

HRESULT CShutter_Gate::Render()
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

void CShutter_Gate::Apply_Transform(const SHUTTERGATE_DESC& desc)
{
	m_pTransformCom->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));
}

void CShutter_Gate::Open()
{
	if (GATE_STATE::CLOSED_IDLE != m_eGateState)
		return;

	m_eGateState = GATE_STATE::OPENING;
	m_pModelCom->Set_Animation(ETOUI(GATE_STATE::OPENING), false);
}

void CShutter_Gate::Close()
{
	if (GATE_STATE::OPEN_IDLE != m_eGateState)
		return;

	m_eGateState = GATE_STATE::CLOSING;
	m_pModelCom->Set_Animation(ETOUI(GATE_STATE::CLOSING), false);

	CGameInstance::Get().Play_Sound(TEXT("Object_m15_cage2door"), 0.5f);
}

/* 플레이어 상호작용이 아니라 외부 트리거(보스 처치 등)로만 열리고 닫힘 */
void CShutter_Gate::Interact(CPlayer& player)
{
}

HRESULT CShutter_Gate::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8542"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Collider_AABB */
	CBounding_AABB::BOUNDING_AABB_DESC AABBDesc{};
	AABBDesc.vSize = float3_t(0.2f, 2.0f, 1.5f);
	AABBDesc.vCenter = float3_t(0.f, AABBDesc.vSize.y * 0.5f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider_AABB"), m_pColliderCom, &AABBDesc)))
		return E_FAIL;

	return S_OK;
}

bool_t CShutter_Gate::Is_PlayerInTriggerZone() const
{
	constexpr f32_t fTriggerHalfDepth = 2.f;
	constexpr f32_t fTriggerHalfWidth = 1.f;

	vector_t vGatePos = m_pTransformCom->Get_State(STATE::POSITION);
	vector_t vRight   = XMVector3Normalize(m_pTransformCom->Get_State(STATE::RIGHT));
	vector_t vLook    = XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK));

	for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player")))
	{
		vector_t vToPlayer = pObj->Get_Transform()->Get_State(STATE::POSITION) - vGatePos;

		f32_t fLocalRight = XMVectorGetX(XMVector3Dot(vToPlayer, vRight));
		f32_t fLocalLook  = XMVectorGetX(XMVector3Dot(vToPlayer, vLook));

		if (fabsf(fLocalLook) <= fTriggerHalfDepth && fabsf(fLocalRight) <= fTriggerHalfWidth)
			return true;
	}

	return false;
}

HRESULT CShutter_Gate::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CShutter_Gate> CShutter_Gate::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CShutter_Gate>(new CShutter_Gate(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CShutter_Gate");

	return move(pInstance);
}

shared_ptr<CPrototype> CShutter_Gate::Clone(void* pArg)
{
	auto pInstance = unique_ptr<CShutter_Gate>(new CShutter_Gate(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CShutter_Gate");

	return pInstance;
}
