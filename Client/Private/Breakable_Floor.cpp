#include "Breakable_Floor.h"

#include "GameInstance.h"
#include "Collision.h"

CBreakable_Floor::CBreakable_Floor(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CBreakable_Floor::~CBreakable_Floor()
{
}

HRESULT CBreakable_Floor::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBreakable_Floor::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (pArg)
	{
		auto pDesc = static_cast<BREAKABLEFLOOR_DESC*>(pArg);
		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	return S_OK;
}

void CBreakable_Floor::Priority_Update(f32_t fTimeDelta)
{
}

void CBreakable_Floor::Update(f32_t fTimeDelta)
{
	if (!m_isBroken && (CGameInstance::Get().Get_DIKeyState(DIK_0) & 0x80))
	{
		m_isBroken = true;
		if (m_pCollisionTarget && m_iCollisionBaseIndex >= 0)
		{
			m_pCollisionTarget->Remove_Triangles(static_cast<uint32_t>(m_iCollisionBaseIndex), 2);
			m_iCollisionBaseIndex = -1;
		}
	}
}

void CBreakable_Floor::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CBreakable_Floor::Render()
{
	if (m_isBroken)
		return S_OK;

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
		if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_LightMapTexture", i, TEXTURE::LIGHTMAP, 0)))
			m_pShaderCom->Bind_Texture("g_LightMapTexture", nullptr);

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CBreakable_Floor::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8510"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBreakable_Floor::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

void CBreakable_Floor::Set_CollisionTarget(shared_ptr<CCollision> pCollision)
{
	m_pCollisionTarget = pCollision;
	if (!pCollision)
		return;

	constexpr f32_t fHalfLocal = 15.f;

	matrix_t matWorld = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr());

	float3_t localCorners[4] = {
		{ -fHalfLocal, 0.3f, +fHalfLocal },
		{ +fHalfLocal, 0.3f, +fHalfLocal },
		{ +fHalfLocal, 0.3f, -fHalfLocal },
		{ -fHalfLocal, 0.3f, -fHalfLocal },
	};

	float3_t w[4];
	for (int32_t i = 0; i < 4; ++i)
		XMStoreFloat3(&w[i], XMVector3TransformCoord(XMLoadFloat3(&localCorners[i]), matWorld));

	vector<COLLISION_TRIANGLE> tris(2);
	tris[0].vPointA = w[0]; tris[0].vPointB = w[1]; tris[0].vPointC = w[2]; tris[0].szMaterial[0] = '\0';
	tris[1].vPointA = w[0]; tris[1].vPointB = w[2]; tris[1].vPointC = w[3]; tris[1].szMaterial[0] = '\0';

	m_iCollisionBaseIndex = static_cast<int32_t>(pCollision->Add_Triangles(tris));
}

unique_ptr<CBreakable_Floor> CBreakable_Floor::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CBreakable_Floor>(new CBreakable_Floor(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CBreakable_Floor");

	return move(pInstance);
}

shared_ptr<CPrototype> CBreakable_Floor::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CPrototype>(new CBreakable_Floor(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CBreakable_Floor");

	return pInstance;
}