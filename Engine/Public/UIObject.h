#pragma once

#include "GameObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CUIObject abstract : public CGameObject
{
public:
	typedef struct tagUIObjectDesc : public CGameObject::GAMEOBJECT_DESC
	{
		f32_t fSizeX, fSizeY;
		f32_t fX, fY;
		float2_t vUVOffset = { 0.f, 0.f };
		float2_t vUVScale = { 1.f, 1.f };
	} UIOBJECT_DESC;

protected:
	CUIObject(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CUIObject();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta);
	virtual void Update(f32_t fTimeDelta);
	virtual void Late_Update(f32_t fTimeDelta);
	virtual HRESULT Render();
	void Set_Rect(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	void Set_Visible(bool_t bVisible) { m_bVisible = bVisible; }
	bool_t Is_Visible() const { return m_bVisible; }

protected:
	f32_t m_fX{}, m_fY{}, m_fSizeX{}, m_fSizeY{};
	float4x4_t m_TransformMatrices[ETOUI(D3DTS::END)] = {};
	f32_t m_fAlpha = {};
	float2_t m_vUVOffset = { 0.f, 0.f };
	float2_t m_vUVScale = { 1.f, 1.f };
	bool_t m_bVisible = { true };

protected:
	void Update_FadeIn(f32_t fTimeDelta, f32_t fSpeed = 0.25f);
	HRESULT Bind_ShaderResource(shared_ptr<class CShader> pShader, const char_t* pConstantName, D3DTS eType);
	static float4x4_t Compute_WorldMatrix(f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
};

NS_END