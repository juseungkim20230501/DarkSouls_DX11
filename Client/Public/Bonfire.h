#pragma once

#include "Client_Defines.h"
#include "GameObject.h"
#include "Interactable.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
class CCollider;
NS_END

NS_BEGIN(Client)

class CTorch;

class CBonfire final : public CGameObject, public IInteractable
{
public:
	typedef struct tagBonfireDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} BONFIRE_DESC;

private:
	CBonfire(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CBonfire();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	bool_t Is_Ignited() const { return m_isIgnited; }
	void Set_Ignited(bool_t isIgnited) { m_isIgnited = isIgnited; }

public:
	virtual f32_t Get_InteractRange() const override { return 2.f; }
	virtual void  Interact(CPlayer& player) override;
	virtual const wchar_t* Get_InteractText(const CPlayer&) const override { return m_isIgnited ? TEXT("화톳불에서 휴식한다") : TEXT("화톳불을 밝힌다"); }

private:
	shared_ptr<CShader>            m_pShaderCom = { nullptr };
	shared_ptr<CModel>             m_pModelCom = { nullptr };
	shared_ptr<CCollider>		   m_pColliderCom = { nullptr };
	shared_ptr<CTorch>             m_pFlame = { nullptr };		/* 점화 시 재사용하는 토치 불꽃 이펙트 */

private:
	bool_t m_isIgnited = { false };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();
	HRESULT Ready_Flame();

public:
	static unique_ptr<CBonfire> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END