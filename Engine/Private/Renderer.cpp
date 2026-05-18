#include "Renderer.h"

CRenderer::CRenderer(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: m_pDevice { pDevice }
	, m_pContext { pContext }
{
}

CRenderer::~CRenderer()
{
}

HRESULT CRenderer::Initialize()
{
#ifdef _DEBUG
	// ����� �������� �ʱ�ȭ ���д� ���� ���࿡ ���� ����
	Initialize_Debug();
#endif // _DEBUG

	return S_OK;
}

HRESULT CRenderer::Add_RenderObject(RENDERGROUP eRenderGroupID, shared_ptr<CGameObject> pRenderObject)
{
	if (!pRenderObject ||
		eRenderGroupID < RENDERGROUP::PRIORITY ||
		eRenderGroupID >= RENDERGROUP::END)
		return E_FAIL;

	m_RenderObjects[ETOUI(eRenderGroupID)].push_back(pRenderObject);

	return S_OK;
}

HRESULT CRenderer::Draw()
{
	if (FAILED(Render_Priority()))
		return E_FAIL;
	if (FAILED(Render_NonBlend()))
		return E_FAIL;
	if (FAILED(Render_Blend()))
		return E_FAIL;
	if (FAILED(Render_UI()))
		return E_FAIL;
	if (FAILED(Render_Cursor()))
		return E_FAIL;

#ifdef _DEBUG
	Render_Debug();
#endif // _DEBUG

	return S_OK;
}

#ifdef _DEBUG
HRESULT CRenderer::Initialize_Debug()
{
	try
	{
		m_pSpriteFont = make_unique<SpriteFont>(
			m_pDevice.Get(),
			TEXT("../Bin/Resources/Fonts/159.spritefont")
		);
	}
	catch (const std::exception&)
	{
		MSG_BOX("Failed to Loaded: spritefont");
		return E_FAIL;
	}

	m_pSpriteBatch = make_unique<SpriteBatch>(m_pContext.Get());

	QueryPerformanceFrequency(&m_CpuTick);
	QueryPerformanceCounter(&m_LastTime);

	return S_OK;
}
#endif // _DEBUG

#ifdef _DEBUG
void CRenderer::Render_Debug()
{
	if (!m_pSpriteBatch || !m_pSpriteFont)
		return;

	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	f32_t fFrameTime = (now.QuadPart - m_LastTime.QuadPart) / static_cast<f32_t>(m_CpuTick.QuadPart);
	m_LastTime = now;

	if (fFrameTime <= 0.f)
		return;

	wchar_t szText[64];
	swprintf_s(szText, L"FPS: %.0f\nFrame: %.2f ms", 1.f / fFrameTime, fFrameTime * 1000.f);

	m_pSpriteBatch->Begin();
	m_pSpriteFont->DrawString(m_pSpriteBatch.get(), szText, float2_t(10.f, 10.f), Colors::Yellow);
	m_pSpriteBatch->End();
}
#endif // _DEBUG

HRESULT CRenderer::Render_Priority()
{
	for (auto& pRenderObject : m_RenderObjects[ETOUI(RENDERGROUP::PRIORITY)])
	{
		if (pRenderObject)
			pRenderObject->Render();
	}

	m_RenderObjects[ETOUI(RENDERGROUP::PRIORITY)].clear();

	return S_OK;
}

HRESULT CRenderer::Render_NonBlend()
{
	for (auto& pRenderObject : m_RenderObjects[ETOUI(RENDERGROUP::NONBLEND)])
	{
		if (pRenderObject)
			pRenderObject->Render();
	}

	m_RenderObjects[ETOUI(RENDERGROUP::NONBLEND)].clear();

	return S_OK;
}

HRESULT CRenderer::Render_Blend()
{
	for (auto& pRenderObject : m_RenderObjects[ETOUI(RENDERGROUP::BLEND)])
	{
		if (pRenderObject)
			pRenderObject->Render();
	}

	m_RenderObjects[ETOUI(RENDERGROUP::BLEND)].clear();

	return S_OK;
}

HRESULT CRenderer::Render_UI()
{
	for (auto& pRenderObject : m_RenderObjects[ETOUI(RENDERGROUP::UI)])
	{
		if (pRenderObject)
			pRenderObject->Render();
	}

	m_RenderObjects[ETOUI(RENDERGROUP::UI)].clear();

	return S_OK;
}

HRESULT CRenderer::Render_Cursor()
{
	for (auto& pRenderObject : m_RenderObjects[ETOUI(RENDERGROUP::CURSOR)])
	{
		if (pRenderObject)
			pRenderObject->Render();
	}

	m_RenderObjects[ETOUI(RENDERGROUP::CURSOR)].clear();

	return S_OK;
}

unique_ptr<CRenderer> CRenderer::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CRenderer>(new CRenderer(pDevice, pContext));

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created: CRenderer");
		return nullptr;
	}

	return pInstance;
}