#include "Cell_Gate.h"

#include "GameInstance.h"
#include "Player.h"

CCell_Gate::CCell_Gate(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext}
{
}

CCell_Gate::~CCell_Gate()
{
}

uint32_t CCell_Gate::Get_NumAnimations() const
{
	return m_pModelCom->Get_NumAnimations();
}

uint32_t CCell_Gate::Get_CurrentAnimIndex() const
{
	return m_pModelCom->Get_CurrentAnimIndex();
}

const char_t* CCell_Gate::Get_AnimationName(uint32_t iAnimIndex) const
{
	return m_pModelCom->Get_AnimationName(iAnimIndex);
}

void CCell_Gate::Set_AnimationIndex(uint32_t iAnimIndex)
{
	m_pModelCom->Set_Animation(iAnimIndex, true);
	m_isOpening = true;
}

HRESULT CCell_Gate::Initialize_Prototype()
{
	if (FAILED(Ready_RasterizerState()))
		return E_FAIL;

	return S_OK;
}

HRESULT CCell_Gate::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_pModelCom->Set_RootMotionBone("o8540 Armature");

	if (pArg)
	{
		const CELLGATE_DESC* pDesc = static_cast<const CELLGATE_DESC*>(pArg);

		m_isMirrored = pDesc->bMirrored;
		Apply_Transform(*pDesc);
	}

	m_pModelCom->Play_Animation(0.f);

	return S_OK;
}

void CCell_Gate::Open()
{
	if (m_isOpening)
		return;

	m_isOpening = true;
	m_pModelCom->Set_Animation(0, false);	// a00_0000 DOOR_OPEN_OUTWARD

	CGameInstance::Get().Play_Sound(TEXT("Object_m10_door_iron_o"), 0.5f);
}

void CCell_Gate::Set_Mirrored(bool_t isMirrored)
{
	if (m_isMirrored == isMirrored)
		return;

	m_isMirrored = isMirrored;
	m_pTransformCom->Set_State(STATE::RIGHT, -m_pTransformCom->Get_State(STATE::RIGHT));
}

void CCell_Gate::Apply_Transform(const CELLGATE_DESC& desc)
{
	m_pTransformCom->Scale(desc.vScale.x, desc.vScale.y, desc.vScale.z);
	m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), desc.fRotation);
	m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(desc.vPosition.x, desc.vPosition.y, desc.vPosition.z, 1.f));

	if (m_isMirrored)
		m_pTransformCom->Set_State(STATE::RIGHT, -m_pTransformCom->Get_State(STATE::RIGHT));
}

void CCell_Gate::Priority_Update(f32_t fTimeDelta)
{
	if (!m_isOpening)
		CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
}

void CCell_Gate::Update(f32_t fTimeDelta)
{
	if (m_isOpening)
		m_pModelCom->Play_Animation(fTimeDelta);

	if (m_pModelCom->Get_CurrentAnimProgress() <= 0.f)
		m_pColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CCell_Gate::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

#ifdef _DEBUG
	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);
#endif // _DEBUG
}

HRESULT CCell_Gate::Render()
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

		if (m_isMirrored)
			m_pContext->RSSetState(m_pRS_CullFront.Get());

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;

		if (m_isMirrored)
			m_pContext->RSSetState(nullptr);
	}

	return S_OK;
}

HRESULT CCell_Gate::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8540"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Collider_AABB */
	CBounding_AABB::BOUNDING_AABB_DESC AABBDesc{};
	AABBDesc.vSize = float3_t(1.5f, 1.8f, 0.2f);
	AABBDesc.vCenter = float3_t(-AABBDesc.vSize.x * 0.5f, AABBDesc.vSize.y * 0.5f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider_AABB"), m_pColliderCom, &AABBDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CCell_Gate::Ready_RasterizerState()
{
	D3D11_RASTERIZER_DESC RSDesc{};
	RSDesc.FillMode = D3D11_FILL_SOLID;
	RSDesc.CullMode = D3D11_CULL_FRONT;
	RSDesc.FrontCounterClockwise = false;
	RSDesc.DepthClipEnable = true;

	if (FAILED(m_pDevice->CreateRasterizerState(&RSDesc, &m_pRS_CullFront)))
		return E_FAIL;

	return S_OK;
}

HRESULT CCell_Gate::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

void CCell_Gate::Interact(CPlayer& player)
{
	player.Enter_Gate(static_pointer_cast<CCell_Gate>(shared_from_this()), CPlayer::PLAYER_STATE::DOOR_OPEN_OUTWARD);
}

unique_ptr<CCell_Gate> CCell_Gate::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CCell_Gate>(new CCell_Gate(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CCell_Gate");

	return move(pInstance);
}

shared_ptr<CPrototype> CCell_Gate::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CCell_Gate>(new CCell_Gate(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CCell_Gate");

	return pInstance;
}