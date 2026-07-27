#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Client)

class CEffect_Particle;

class CTorch final : public CGameObject
{
public:
	typedef struct tagTorchDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		f32_t    fScale = { 1.f };					/* 불꽃 빌보드 크기 */
		float4_t vColor = { 1.f, 1.f, 1.f, 1.f };	/* 불꽃 색 틴트 (가산 블렌드) */

	} TORCH_DESC;

private:
	CTorch(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CTorch();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_Color(float4_t vColor);

private:
	shared_ptr<CEffect_Particle> m_pEffect = { nullptr };
	float4_t                     m_vColor = { 1.f, 1.f, 1.f, 1.f };
	f32_t                        m_fScale = { 1.f };

private:
	HRESULT Ready_Effect();
	HRESULT Ready_Light();

public:
	static unique_ptr<CTorch> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END