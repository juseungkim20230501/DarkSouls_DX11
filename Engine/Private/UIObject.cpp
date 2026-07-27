#include "UIObject.h"

#include "GameInstance.h"

CUIObject::CUIObject(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CUIObject::~CUIObject()
{
}

HRESULT CUIObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CUIObject::Initialize(void* pArg)
{
	auto pDesc = static_cast<UIOBJECT_DESC*>(pArg);

	m_fSizeX = pDesc->fSizeX;
	m_fSizeY = pDesc->fSizeY;

	m_fX = pDesc->fX;
	m_fY = pDesc->fY;

	m_vUVOffset = pDesc->vUVOffset;
	m_vUVScale = pDesc->vUVScale;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	Set_Rect(m_fX, m_fY, m_fSizeX, m_fSizeY);

	XMStoreFloat4x4(&m_TransformMatrices[ETOUI(D3DTS::VIEW)], XMMatrixIdentity());

	XMStoreFloat4x4(&m_TransformMatrices[ETOUI(D3DTS::PROJ)],
		XMMatrixOrthographicLH(CGameInstance::Get().Get_ViewportSize().x, CGameInstance::Get().Get_ViewportSize().y, 0.f, 1.f));

	return S_OK;
}

void CUIObject::Priority_Update(f32_t fTimeDelta)
{
}

void CUIObject::Update(f32_t fTimeDelta)
{
}

void CUIObject::Late_Update(f32_t fTimeDelta)
{
}

HRESULT CUIObject::Render()
{
	return S_OK;
}

void CUIObject::Set_Rect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	m_fX = fX;
	m_fY = fY;
	m_fSizeX = fSizeX;
	m_fSizeY = fSizeY;

	/* CTransform::Scale renormalizes the current RIGHT/UP axes, so scaling to exactly 0
	   collapses them to a zero vector; the next Scale() call then normalizes a zero-length
	   vector into NaN, permanently breaking the transform even if size is fixed afterward. */
	m_pTransformCom->Scale(max(m_fSizeX, 0.01f), max(m_fSizeY, 0.01f));
	m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(
			m_fX - CGameInstance::Get().Get_ViewportSize().x * 0.5f,
			-m_fY + CGameInstance::Get().Get_ViewportSize().y * 0.5f,
			0.f, 1.f));
}

void CUIObject::Update_FadeIn(f32_t fTimeDelta, f32_t fSpeed)
{
	m_fAlpha = min(1.f, m_fAlpha + fTimeDelta * fSpeed);
}

HRESULT CUIObject::Bind_ShaderResource(shared_ptr<class CShader> pShader, const char_t* pConstantName, D3DTS eType)
{
	return pShader->Bind_Matrix(pConstantName, &m_TransformMatrices[ETOUI(eType)]);
}

float4x4_t CUIObject::Compute_WorldMatrix(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	float4x4_t WorldMatrix{};

	XMStoreFloat4x4(&WorldMatrix,
		XMMatrixScaling(max(fSizeX, 0.01f), max(fSizeY, 0.01f), 1.f) *
		XMMatrixTranslation(
			fX - CGameInstance::Get().Get_ViewportSize().x * 0.5f,
			-fY + CGameInstance::Get().Get_ViewportSize().y * 0.5f,
			0.f));

	return WorldMatrix;
}
