#include "Wrecking_Ball.h"

#include "GameInstance.h"

CWrecking_Ball::CWrecking_Ball(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CWrecking_Ball::~CWrecking_Ball()
{
}

uint32_t CWrecking_Ball::Get_NumAnimations() const
{
	return m_pModelCom->Get_NumAnimations();
}

uint32_t CWrecking_Ball::Get_CurrentAnimIndex() const
{
	return m_pModelCom->Get_CurrentAnimIndex();
}

const char_t* CWrecking_Ball::Get_AnimationName(uint32_t iAnimIndex) const
{
	return m_pModelCom->Get_AnimationName(iAnimIndex);
}

void CWrecking_Ball::Set_AnimationIndex(uint32_t iAnimIndex)
{
	m_pModelCom->Set_Animation(iAnimIndex, true);
}

HRESULT CWrecking_Ball::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CWrecking_Ball::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (pArg)
	{
		const WRECKINGBALL_DESC* pDesc = static_cast<const WRECKINGBALL_DESC*>(pArg);

		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	m_pModelCom->Set_Animation(0, false);

	return S_OK;
}

void CWrecking_Ball::Priority_Update(f32_t fTimeDelta)
{
}

void CWrecking_Ball::Update(f32_t fTimeDelta)
{
	if (!m_isPlaying && Is_PlayerNearby())
		m_isPlaying = true;

	if (m_isPlaying)
	{
		if (true == m_pModelCom->Play_Animation(fTimeDelta))
			m_isPlaying = false;
	}
	else
	{
		m_pModelCom->Play_Animation(0.f);
	}

	matrix_t matWorld = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr());
	matrix_t matBallBone = m_pModelCom->Get_BoneMatrix("o1330_00");
	m_pColliderCom->Update(matBallBone * matWorld);
}

void CWrecking_Ball::Play()
{
	m_isPlaying = true;
}

void CWrecking_Ball::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

#ifdef _DEBUG
	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);
#endif // _DEBUG
}

HRESULT CWrecking_Ball::Render()
{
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

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CWrecking_Ball::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8530"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Head_Collider_Sphere */
	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc{};
	SphereDesc.vCenter = float3_t(0.f, 0.f, 0.f);
	SphereDesc.fRadius = 0.6f;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider_Sphere"), m_pColliderCom, &SphereDesc)))
		return E_FAIL;

	return S_OK;
}

bool_t CWrecking_Ball::Is_PlayerNearby() const
{
	constexpr f32_t fTriggerRange = 10.f;

	vector_t vBallPos = m_pTransformCom->Get_State(STATE::POSITION);

	for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player")))
	{
		vector_t vDiff = pObj->Get_Transform()->Get_State(STATE::POSITION) - vBallPos;

		if (XMVectorGetX(XMVector3Length(vDiff)) <= fTriggerRange)
			return true;
	}

	return false;
}

HRESULT CWrecking_Ball::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CWrecking_Ball> CWrecking_Ball::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CWrecking_Ball>(new CWrecking_Ball(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CWrecking_Ball");

	return move(pInstance);
}

shared_ptr<CPrototype> CWrecking_Ball::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CWrecking_Ball>(new CWrecking_Ball(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CWrecking_Ball");

	return pInstance;
}
