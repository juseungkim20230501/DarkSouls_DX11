#include "CustomFont.h"

CCustomFont::CCustomFont(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pCotnext)
    : m_pDevice { pDevice }
    , m_pContext { pCotnext }
{
}

CCustomFont::~CCustomFont()
{
}

HRESULT CCustomFont::Initialize(const tchar_t* pFontFilePath)
{
    m_pBatch = make_unique<SpriteBatch>(m_pContext.Get());
    m_pFont = make_unique<SpriteFont>(m_pDevice.Get(), pFontFilePath);

    return S_OK;
}

void CCustomFont::Draw(const tchar_t* pText, const float2_t& vPosition, fvector_t vColor, f32_t fRoation, const float2_t& vOrigin, f32_t fScale)
{
    m_pBatch->Begin();
    m_pFont->DrawString(m_pBatch.get(), pText, vPosition, vColor, fRoation, vOrigin, fScale);
    m_pBatch->End();
}

unique_ptr<CCustomFont> CCustomFont::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const tchar_t* pFontFilePath)
{
    auto pInstance = unique_ptr<CCustomFont>(new CCustomFont(pDevice, pContext));

    if (FAILED(pInstance->Initialize(pFontFilePath)))
    {
        MSG_BOX("Failed to Created : CCustomFont");
        return nullptr;
    }

    return pInstance;
}
