#include "Shield.h"

#include "GameInstance.h"

#include "Player.h"

CShield::CShield(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CPartObject { pDevice, pContext }
{
}

CShield::~CShield()
{
}

HRESULT CShield::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CShield::Initialize(void* pArg)
{
    auto	pDesc = static_cast<CShield::SHIELD_DESC*>(pArg);
    m_pParentState = pDesc->pParentState;
    m_pSocketModelCom = pDesc->pSocketModel;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    m_pTransformCom->Rotation(XMVectorSet(1.f, 0.f, 0.f, 0.f), 90.f);

    return S_OK;
}

void CShield::Priority_Update(f32_t fTimeDelta)
{
}

void CShield::Update(f32_t fTimeDelta)
{
    matrix_t		SocketMatrix = m_pSocketModelCom->Get_BoneMatrix("L_Shield");

    for (uint32_t i = 0; i < 3; i++)
    {
        SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);
    }

    matrix_t ChildMatrix = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * SocketMatrix;

    __super::Update_CombinedWorldMatrix(ChildMatrix);

    m_pColliderCom->Update(XMLoadFloat4x4(&m_CombinedWorldMatrix));
}

void CShield::Late_Update(f32_t fTimeDelta)
{
    CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONBLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CShield::Render()
{
    CPlayer::PLAYER_STATE eState = static_cast<CPlayer::PLAYER_STATE>(*m_pParentState);
    if (CPlayer::PLAYER_STATE::LADDER_DOWN_START == eState ||
        CPlayer::PLAYER_STATE::LADDER_DOWN_1 == eState ||
        CPlayer::PLAYER_STATE::LADDER_DOWN_2 == eState ||
        CPlayer::PLAYER_STATE::LADDER_IDLE_1 == eState ||
        CPlayer::PLAYER_STATE::LADDER_IDLE_2 == eState ||
        CPlayer::PLAYER_STATE::LADDER_DOWN_END == eState ||
        CPlayer::PLAYER_STATE::LADDER_UP_1 == eState ||
        CPlayer::PLAYER_STATE::LADDER_UP_2 == eState ||
        CPlayer::PLAYER_STATE::LADDER_UP_END_1 == eState ||
        CPlayer::PLAYER_STATE::LADDER_UP_END_2 == eState)
        return S_OK;

    if (FAILED(Bind_ShaderResources()))
        return E_FAIL;

    uint32_t		iNumMeshes = m_pModelCom->Get_NumMeshes();

    for (uint32_t i = 0; i < iNumMeshes; i++)
    {
        if (FAILED(m_pModelCom->Bind_Material(m_pShaderCom, "g_DiffuseTexture", i, TEXTURE::DIFFUSE, 0)))
            return E_FAIL;

        if (FAILED(m_pShaderCom->Begin(0)))
            return E_FAIL;

        if (FAILED(m_pModelCom->Render(i)))
            return E_FAIL;
    }

#ifdef _DEBUG
    m_pColliderCom->Render();
#endif // _DEBUG

    return S_OK;
}

HRESULT CShield::Ready_Components()
{
    /* For.Com_Shader */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Shader_VtxMesh"),
        TEXT("Com_Shader"), m_pShaderCom)))
        return E_FAIL;

    /* For.Com_Model */
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Model_Shield_Spider_Shield"),
        TEXT("Com_Model"), m_pModelCom)))
        return E_FAIL;

    /* For. Com_Collider_OBB */
    CBounding_OBB::BOUNDING_OBB_DESC OBBDesc{};
    OBBDesc.vSize = float3_t(0.1f, 0.6f, 0.5f);
    OBBDesc.vCenter = float3_t(-0.1f, 0.f, 0.f);
    OBBDesc.vDegree = float3_t(0.f, -10.f, 0.f);

    if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_OBB"),
        TEXT("Com_Collider_OBB"), m_pColliderCom, &OBBDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT CShield::Bind_ShaderResources()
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

unique_ptr<CShield> CShield::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto pInstance = unique_ptr<CShield>(new CShield(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
        MSG_BOX("Failed to Created: CShield");

    return move(pInstance);
}

shared_ptr<CPrototype> CShield::Clone(void* pArg)
{
    auto pInstance = shared_ptr<CShield>(new CShield(*this));

    if (FAILED(pInstance->Initialize(pArg)))
        MSG_BOX("Failed to Cloned: CShield");

    return pInstance;
}