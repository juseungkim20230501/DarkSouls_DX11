#include "Breakable_Balcony.h"

#include "GameInstance.h"
#include "Collision.h"
#include "Player.h"
#include "Asylum_Demon.h"
#include "Camera_Player.h"

CBreakable_Balcony::CBreakable_Balcony(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CBreakable_Balcony::~CBreakable_Balcony()
{
}

HRESULT CBreakable_Balcony::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBreakable_Balcony::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (pArg)
	{
		auto pDesc = static_cast<BREAKABLEBALCONY_DESC*>(pArg);
		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	return S_OK;
}

void CBreakable_Balcony::Priority_Update(f32_t fTimeDelta)
{
}

void CBreakable_Balcony::Update(f32_t fTimeDelta)
{
	if (!m_isBroken && (CGameInstance::Get().Get_DIKeyState(DIK_6) & 0x80))
	{
		m_isBroken = true;
		if (m_pCollisionTarget && m_iCollisionBaseIndex >= 0)
		{
			m_pCollisionTarget->Remove_Triangles(static_cast<uint32_t>(m_iCollisionBaseIndex), 2);
			m_iCollisionBaseIndex = -1;
		}
	}

	if (!m_isBroken && Is_PlayerOn())
	{
		const auto& CameraObjects = CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Camera"));
		if (!CameraObjects.empty())
		{
			if (auto pCamera = dynamic_pointer_cast<CCamera_Player>(CameraObjects.front()))
				pCamera->Set_ZoneOverride(1.8f, XMConvertToRadians(75.f));
		}

		for (const auto& pObj : CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Boss")))
		{
			if (auto pBoss = dynamic_pointer_cast<CAsylum_Demon>(pObj))
				pBoss->Show_HPGauge();
		}

		if (!m_isPlayingSound)
		{
			CGameInstance::Get().Play_Sound(TEXT("BGM_m180100001"), 0.5f);
			m_isPlayingSound = true;
		}
	}
}

bool_t CBreakable_Balcony::Is_PlayerOn() const
{
	const auto& PlayerObjects = CGameInstance::Get().Get_GameObjects_in_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Player"));
	if (PlayerObjects.empty())
		return false;

	auto pPlayer = dynamic_pointer_cast<CPlayer>(PlayerObjects.front());
	if (!pPlayer)
		return false;

	matrix_t matWorld   = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr());
	matrix_t matInvWorld = XMMatrixInverse(nullptr, matWorld);

	vector_t vPlayerPos  = pPlayer->Get_Transform()->Get_State(STATE::POSITION);
	vector_t vLocalPos   = XMVector3TransformCoord(vPlayerPos, matInvWorld);

	constexpr f32_t fHalfY = 1.5f;

	return fabsf(XMVectorGetX(vLocalPos)) <= m_fHalfX
		&& fabsf(XMVectorGetZ(vLocalPos)) <= m_fHalfZ
		&& fabsf(XMVectorGetY(vLocalPos) - 2.1f) <= fHalfY;
}

void CBreakable_Balcony::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CBreakable_Balcony::Render()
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

HRESULT CBreakable_Balcony::Ready_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxAnimMesh"),
		TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_o8700"),
		TEXT("Com_Model"), m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBreakable_Balcony::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;
	if (FAILED(CGameInstance::Get().Bind_Transform(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	return S_OK;
}

void CBreakable_Balcony::Set_CollisionTarget(shared_ptr<CCollision> pCollision)
{
	m_pCollisionTarget = pCollision;
	if (!pCollision)
		return;

	matrix_t matWorld = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr());

	float3_t localCorners[4] = {
		{ -m_fHalfX, 2.1f, +m_fHalfZ },
		{ +m_fHalfX, 2.1f, +m_fHalfZ },
		{ +m_fHalfX, 2.1f, -m_fHalfZ },
		{ -m_fHalfX, 2.1f, -m_fHalfZ },
	};

	float3_t w[4];
	for (int32_t i = 0; i < 4; ++i)
		XMStoreFloat3(&w[i], XMVector3TransformCoord(XMLoadFloat3(&localCorners[i]), matWorld));

	vector<COLLISION_TRIANGLE> tris(2);
	tris[0].vPointA = w[0]; tris[0].vPointB = w[1]; tris[0].vPointC = w[2]; tris[0].szMaterial[0] = '\0';
	tris[1].vPointA = w[0]; tris[1].vPointB = w[2]; tris[1].vPointC = w[3]; tris[1].szMaterial[0] = '\0';

	m_iCollisionBaseIndex = static_cast<int32_t>(pCollision->Add_Triangles(tris));
}

unique_ptr<CBreakable_Balcony> CBreakable_Balcony::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CBreakable_Balcony>(new CBreakable_Balcony(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CBreakable_Balcony");

	return move(pInstance);
}

shared_ptr<CPrototype> CBreakable_Balcony::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CPrototype>(new CBreakable_Balcony(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CBreakable_Balcony");

	return pInstance;
}
