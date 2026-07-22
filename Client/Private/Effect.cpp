#include "Effect.h"

#include "GameInstance.h"

CEffect::CEffect(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CEffect::~CEffect()
{
}

HRESULT CEffect::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (pArg)
	{
		const EFFECT_DESC* pDesc = static_cast<const EFFECT_DESC*>(pArg);

		m_pOwnerTransform = pDesc->pOwnerTransform;
		m_vOffset = pDesc->vOffset;
		m_hasOwner = !m_pOwnerTransform.expired();
	}

	Follow_Owner();

	return S_OK;
}

void CEffect::Update(f32_t fTimeDelta)
{
	Follow_Owner();
}

void CEffect::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::BLEND, static_pointer_cast<CGameObject>(shared_from_this()));
}

void CEffect::Follow_Owner()
{
	auto pOwnerTransform = m_pOwnerTransform.lock();
	if (!pOwnerTransform)
		return;

	matrix_t OwnerWorldMatrix = XMLoadFloat4x4(pOwnerTransform->Get_WorldMatrixPtr());
	vector_t vPosition = XMVector3TransformCoord(XMLoadFloat3(&m_vOffset), OwnerWorldMatrix);

	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(vPosition, 1.f));
}
