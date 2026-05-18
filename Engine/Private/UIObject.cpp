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

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	m_pTransformCom->Scale(m_fSizeX, m_fSizeY);
	m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(
			m_fX - CGameInstance::Get().Get_ViewportSize().x * 0.5f,
			-m_fY + CGameInstance::Get().Get_ViewportSize().y * 0.5f,
			0.f, 1.f));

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

void CUIObject::Update_FadeIn(f32_t fTimeDelta, f32_t fSpeed)
{
	m_fAlpha = min(1.f, m_fAlpha + fTimeDelta * fSpeed);
}

HRESULT CUIObject::Bind_ShaderResource(shared_ptr<class CShader> pShader, const char_t* pConstantName, D3DTS eType)
{
	return pShader->Bind_Matrix(pConstantName, &m_TransformMatrices[ETOUI(eType)]);
}
