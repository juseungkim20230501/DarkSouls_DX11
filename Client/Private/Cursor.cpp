#include "Cursor.h"

#include "GameInstance.h"

CCursor::CCursor(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject(pDevice, pContext)
{
}

CCursor::~CCursor()
{
}

HRESULT CCursor::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCursor::Initialize(void* pArg)
{
	ShowCursor(false);

	CURSOR_DESC Desc{};

	Desc.fSizeX = 30.f;
	Desc.fSizeY = 32.f;
	Desc.fX = 640.f;
	Desc.fY = 360.f;

	if (FAILED(__super::Initialize(&Desc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	return S_OK;
}

void CCursor::Priority_Update(f32_t fTimeDelta)
{
}

void CCursor::Update(f32_t fTimeDelta)
{
	Update_Position();
}

void CCursor::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::CURSOR, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CCursor::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(1)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CCursor::Ready_Components()
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Texture_Cursor"), TEXT("Com_Texture"), m_pTextureCom)))
		return E_FAIL;

	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}
HRESULT CCursor::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
		return E_FAIL;

	return S_OK;
}

void CCursor::Update_Position()
{
	POINT ptMouse{};
	GetCursorPos(&ptMouse);
	ScreenToClient(g_hWnd, &ptMouse);

	float2_t vViewport = CGameInstance::Get().Get_ViewportSize();

	m_pTransformCom->Set_State(STATE::POSITION,
		XMVectorSet(
			ptMouse.x - vViewport.x * 0.5f + m_fSizeX * 0.5f - 4.f,
			-ptMouse.y + vViewport.y * 0.5f - m_fSizeY * 0.5f + 13.f,
			0.f, 1.f));
}

unique_ptr<CCursor> CCursor::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CCursor>(new CCursor(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created : CCursor");

	return move(pInstance);
}

shared_ptr<CPrototype> CCursor::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CCursor>(new CCursor(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned : CCursor");

	return pInstance;
}
