#pragma once

#include "Client_Defines.h"
#include "GameObject.h"
#include "Interactable.h"

NS_BEGIN(Client)

class CVFX_Particle;

class CItem final : public CGameObject, public IInteractable
{
public:
	typedef struct tagItemDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		ITEM_ID  eItemID = {};
		int32_t  iCount = { 1 };
		float4_t vColor = { 1.f, 1.f, 1.f, 1.f };
	} ITEM_DESC;

private:
	CItem(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CItem();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	virtual f32_t Get_InteractRange() const override { return 1.f; }
	virtual void  Interact(CPlayer& player) override;

public:
	void Set_Color(float4_t vColor);

private:
	ITEM_ID m_eItemID = {};
	int32_t m_iCount = { 1 };

private:
	shared_ptr<CVFX_Particle> m_pVFXCom = { nullptr };

private:
	HRESULT Ready_Components();

public:
	static unique_ptr<CItem> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END