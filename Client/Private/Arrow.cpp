#include "Arrow.h"

#include "GameInstance.h"

namespace
{
	constexpr f32_t fArrow_Speed    = 15.f;
	constexpr f32_t fArrow_LifeTime = 7.f;
	constexpr f32_t fArrow_ShaftCorrectionDegree = -90.f;
}

CArrow::CArrow(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject{ pDevice, pContext }
{
}

CArrow::~CArrow()
{
}

HRESULT CArrow::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CArrow::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	m_isActive = false;

	return S_OK;
}

void CArrow::Priority_Update(f32_t fTimeDelta)
{
}

void CArrow::Update(f32_t fTimeDelta)
{
	if (!m_isActive)
		return;

	vector_t vDir    = XMLoadFloat3(&m_vDirection);
	vector_t vCurPos = m_pTransformCom->Get_State(STATE::POSITION);
	f32_t    fMoveDistance = fArrow_Speed * fTimeDelta;

	if (m_pCollisionCom)
	{
		/* 화살은 바닥과 거의 수평으로 멀리 날아가므로, 원점 그대로 레이캐스트하면 바닥의
		   작은 턱/계단 하나만 스쳐도 즉시 박혀서 사라짐(사거리가 멀수록 그런 지점을 지날 확률이 커짐).
		   벽은 위아래로 두껍고 바닥 턱은 얇으니, 살짝 위로 띄운 지점에서만 검사해서 진짜 벽만 막게 함. */
		constexpr f32_t fWallCheckHeightOffset = 0.3f;
		vector_t vCheckOrigin = vCurPos + XMVectorSet(0.f, fWallCheckHeightOffset, 0.f, 0.f);

		f32_t fHitDistance = {};
		if (m_pCollisionCom->Raycast(vCheckOrigin, vDir, fMoveDistance, &fHitDistance))
		{
			m_pTransformCom->Set_State(STATE::POSITION, vCurPos + vDir * fHitDistance);
			Deactivate();
			return;
		}
	}

	m_pTransformCom->Set_State(STATE::POSITION, vCurPos + vDir * fMoveDistance);

	m_fLifeTime -= fTimeDelta;
	if (m_fLifeTime <= 0.f)
	{
		Deactivate();
		return;
	}

	m_pColliderCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));

	CGameInstance::Get().Add_HitBox(m_pColliderCom, this, ETOI(TEAM::ENEMY), m_fDamage,
		[this](CGameObject*) { Deactivate(); });
}

void CArrow::Late_Update(f32_t fTimeDelta)
{
	if (!m_isActive)
		return;

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));

#ifdef _DEBUG
	CGameInstance::Get().Add_DebugComponent(m_pColliderCom);
#endif // _DEBUG
}

HRESULT CArrow::Render()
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

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

void CArrow::Fire(fvector_t vStartPos, fvector_t vTargetPos, f32_t fDamage)
{
	m_pTransformCom->Set_State(STATE::POSITION, vStartPos);
	m_pTransformCom->LookAt(vTargetPos);

	/* 샤프트(UP)가 진행방향(LOOK)을 향하도록 RIGHT축 기준으로 UP<->LOOK을 스왑 */
	vector_t vRightAxis = XMVector3Normalize(m_pTransformCom->Get_State(STATE::RIGHT));
	matrix_t matCorrect = XMMatrixRotationAxis(vRightAxis, XMConvertToRadians(fArrow_ShaftCorrectionDegree));

	m_pTransformCom->Set_State(STATE::UP,   XMVector3TransformNormal(m_pTransformCom->Get_State(STATE::UP),   matCorrect));
	m_pTransformCom->Set_State(STATE::LOOK, XMVector3TransformNormal(m_pTransformCom->Get_State(STATE::LOOK), matCorrect));

	XMStoreFloat3(&m_vDirection, XMVector3Normalize(vTargetPos - vStartPos));

	m_fDamage   = fDamage;
	m_fLifeTime = fArrow_LifeTime;
	m_isActive  = true;
}

void CArrow::Deactivate()
{
	m_isActive = false;
}

HRESULT CArrow::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_WP_A_1100"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	/* For. Com_Collider_Sphere */
	CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc{};
	SphereDesc.vCenter = float3_t(0.f, -2.5f, 0.f);
	SphereDesc.fRadius = 0.15f;

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider_Sphere"), m_pColliderCom, &SphereDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CArrow::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CArrow> CArrow::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CArrow>(new CArrow(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CArrow");

	return move(pInstance);
}

shared_ptr<CPrototype> CArrow::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CArrow>(new CArrow(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CArrow");

	return pInstance;
}
