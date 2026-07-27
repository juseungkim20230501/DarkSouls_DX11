#include "Text.h"

#include "GameInstance.h"

const wchar_t* const CText::s_PageNames[CText::PAGE_COUNT] = {
	TEXT("0000"), TEXT("0001"), TEXT("0002"), TEXT("0003"), TEXT("0004"),
	TEXT("0005"), TEXT("0006"), TEXT("0007"), TEXT("0008"), TEXT("0009"),
	TEXT("1000"), TEXT("1001"), TEXT("1002"), TEXT("1003"), TEXT("1004"),
	TEXT("1005"), TEXT("1006"), TEXT("1007"), TEXT("1008"), TEXT("1009"),
	TEXT("1010"), TEXT("1011"), TEXT("1012"),
};

namespace
{
	typedef struct tagFontGlyph
	{
		uint32_t iCode;
		uint16_t iTexIndex, iPreSpace, iWidth, iAdvance;
		float2_t vUV1, vUV2;
	} FONT_GLYPH;

	vector<FONT_GLYPH> g_FontGlyphs;
	uint32_t g_iFontTexWidth = {}, g_iFontTexHeight = {}, g_iFontFullWidth = {};
	bool_t g_isFontGlyphsLoaded = { false };

	bool_t Load_FontGlyphs()
	{
		if (g_isFontGlyphsLoaded)
			return true;

		FILE* fp = nullptr;
		fopen_s(&fp, "../Bin/Resources/Fonts/DSFont24.fnt", "rb");
		if (!fp)
			return false;

		char szMagic[4];
		fread(szMagic, 1, 4, fp);

		uint32_t iTexWidth = {}, iTexHeight = {}, iTexCount = {}, iFullWidth = {}, iGlyphCount = {};
		fread(&iTexWidth, sizeof(uint32_t), 1, fp);
		fread(&iTexHeight, sizeof(uint32_t), 1, fp);
		fread(&iTexCount, sizeof(uint32_t), 1, fp);
		fread(&iFullWidth, sizeof(uint32_t), 1, fp);
		fread(&iGlyphCount, sizeof(uint32_t), 1, fp);

		g_iFontTexWidth = iTexWidth;
		g_iFontTexHeight = iTexHeight;
		g_iFontFullWidth = iFullWidth;

		g_FontGlyphs.resize(iGlyphCount);
		for (uint32_t i = 0; i < iGlyphCount; ++i)
		{
			FONT_GLYPH& glyph = g_FontGlyphs[i];
			fread(&glyph.iCode, sizeof(uint32_t), 1, fp);
			fread(&glyph.iTexIndex, sizeof(uint16_t), 1, fp);
			fread(&glyph.iPreSpace, sizeof(uint16_t), 1, fp);
			fread(&glyph.iWidth, sizeof(uint16_t), 1, fp);
			fread(&glyph.iAdvance, sizeof(uint16_t), 1, fp);
			fread(&glyph.vUV1, sizeof(float2_t), 1, fp);
			fread(&glyph.vUV2, sizeof(float2_t), 1, fp);
		}

		fclose(fp);

		g_isFontGlyphsLoaded = true;
		return true;
	}

	/* g_FontGlyphs is sorted by code (produced offline by the CCM converter script) */
	const FONT_GLYPH* Find_FontGlyph(uint32_t iCode)
	{
		int32_t iLo = 0, iHi = static_cast<int32_t>(g_FontGlyphs.size()) - 1;

		while (iLo <= iHi)
		{
			int32_t iMid = (iLo + iHi) / 2;

			if (g_FontGlyphs[iMid].iCode == iCode)
				return &g_FontGlyphs[iMid];
			else if (g_FontGlyphs[iMid].iCode < iCode)
				iLo = iMid + 1;
			else
				iHi = iMid - 1;
		}

		return nullptr;
	}
}

CText::CText(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CUIObject { pDevice, pContext }
{
}

CText::~CText()
{
}

HRESULT CText::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CText::Initialize(void* pArg)
{
	auto pDesc = static_cast<TEXT_DESC*>(pArg);

	m_fScale = pDesc->fScale;
	m_bFadeIn = pDesc->bFadeIn;
	m_bCentered = pDesc->bCentered;

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (!Load_FontGlyphs())
		return E_FAIL;

	m_fAlpha = m_bFadeIn ? 0.f : 1.f;

	return S_OK;
}

void CText::Priority_Update(f32_t fTimeDelta)
{
}

void CText::Update(f32_t fTimeDelta)
{
	if (m_bFadeIn)
		__super::Update_FadeIn(fTimeDelta);
}

void CText::Late_Update(f32_t fTimeDelta)
{
	if (!m_bVisible || m_strText.empty())
		return;

	CGameInstance::Get().Add_RenderObject(RENDERGROUP::UI, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CText::Render()
{
	f32_t fCursorX = m_fX;

	if (m_bCentered)
		fCursorX -= Compute_TextWidth() * 0.5f;

	for (wchar_t ch : m_strText)
	{
		const FONT_GLYPH* pGlyph = Find_FontGlyph(static_cast<uint32_t>(ch));

		if (!pGlyph)
		{
			fCursorX += g_iFontFullWidth * 0.5f * m_fScale;
			continue;
		}

		f32_t fGlyphSizeX = (pGlyph->vUV2.x - pGlyph->vUV1.x) * g_iFontTexWidth * m_fScale;
		f32_t fGlyphSizeY = (pGlyph->vUV2.y - pGlyph->vUV1.y) * g_iFontTexHeight * m_fScale;

		f32_t fQuadX = fCursorX + pGlyph->iPreSpace * m_fScale + fGlyphSizeX * 0.5f;
		f32_t fQuadY = m_fY;

		float4x4_t WorldMatrix = Compute_WorldMatrix(fQuadX, fQuadY, fGlyphSizeX, fGlyphSizeY);
		float2_t vUVScale = { pGlyph->vUV2.x - pGlyph->vUV1.x, pGlyph->vUV2.y - pGlyph->vUV1.y };

		if (FAILED(Bind_ShaderResources(m_pTextureCom_Pages[pGlyph->iTexIndex], WorldMatrix, pGlyph->vUV1, vUVScale)))
			return E_FAIL;

		if (FAILED(m_pVIBufferCom->Bind_Resources()))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(2)))
			return E_FAIL;

		if (FAILED(m_pVIBufferCom->Render()))
			return E_FAIL;

		fCursorX += pGlyph->iAdvance * m_fScale;
	}

	return S_OK;
}

f32_t CText::Compute_TextWidth() const
{
	f32_t fWidth = 0.f;

	for (wchar_t ch : m_strText)
	{
		const FONT_GLYPH* pGlyph = Find_FontGlyph(static_cast<uint32_t>(ch));

		fWidth += pGlyph ? pGlyph->iAdvance * m_fScale : g_iFontFullWidth * 0.5f * m_fScale;
	}

	return fWidth;
}

HRESULT CText::Ready_Components()
{
	for (uint32_t i = 0; i < PAGE_COUNT; ++i)
	{
		wstring_t strProtoTag = TEXT("Prototype_Component_Texture_DSFont24_");
		strProtoTag += s_PageNames[i];

		wstring_t strComTag = TEXT("Com_Texture_Page_");
		strComTag += s_PageNames[i];

		if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), strProtoTag, strComTag, m_pTextureCom_Pages[i])))
			return E_FAIL;
	}

	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_Shader_VtxTex"), TEXT("Com_Shader"), m_pShaderCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CText::Bind_ShaderResources(shared_ptr<CTexture> pTextureCom, const float4x4_t& WorldMatrix, const float2_t& vUVOffset, const float2_t& vUVScale)
{
	if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &WorldMatrix)))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ViewMatrix", D3DTS::VIEW)))
		return E_FAIL;

	if (FAILED(__super::Bind_ShaderResource(m_pShaderCom, "g_ProjMatrix", D3DTS::PROJ)))
		return E_FAIL;

	if (FAILED(pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(f32_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVOffset", &vUVOffset, sizeof(float2_t))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vUVScale", &vUVScale, sizeof(float2_t))))
		return E_FAIL;

	return S_OK;
}

unique_ptr<CText> CText::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CText>(new CText(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CText");

	return move(pInstance);
}

shared_ptr<CPrototype> CText::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CText>(new CText(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CText");

	return pInstance;
}
