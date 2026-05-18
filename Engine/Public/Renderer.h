#pragma once

#include "GameObject.h"

NS_BEGIN(Engine)

class CRenderer final
{
private:
	CRenderer(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CRenderer();

public:
	HRESULT Initialize();
	HRESULT Add_RenderObject(RENDERGROUP eRenderGroupID, shared_ptr<CGameObject> pRenderObject);
	HRESULT Draw();

private:
	ComPtr<ID3D11Device> m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext> m_pContext = { nullptr };
	list<shared_ptr<CGameObject>> m_RenderObjects[ETOUI(RENDERGROUP::END)];

#ifdef _DEBUG
	unique_ptr<SpriteBatch> m_pSpriteBatch = { nullptr };
	unique_ptr<SpriteFont>  m_pSpriteFont = { nullptr };
	LARGE_INTEGER m_LastTime = {};
	LARGE_INTEGER m_CpuTick = {};
#endif // _DEBUG

private:
	HRESULT Render_Priority();
	HRESULT Render_NonBlend();
	HRESULT Render_Blend();
	HRESULT Render_UI();
	HRESULT Render_Cursor();

#ifdef _DEBUG
	HRESULT Initialize_Debug();
	void    Render_Debug();
#endif // _DEBUG

public:
	static unique_ptr<CRenderer> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
};

NS_END