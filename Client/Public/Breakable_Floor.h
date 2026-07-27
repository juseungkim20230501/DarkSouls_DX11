#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
class CCollision;
NS_END

NS_BEGIN(Client)

class CBreakable_Floor final : public CGameObject
{
public:
	typedef struct tagBreakableFloorDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} BREAKABLEFLOOR_DESC;

private:
	CBreakable_Floor(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CBreakable_Floor();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_CollisionTarget(shared_ptr<CCollision> pCollision);

private:
	shared_ptr<CShader>            m_pShaderCom       = { nullptr };
	shared_ptr<CModel>             m_pModelCom        = { nullptr };
	shared_ptr<CCollision> m_pCollisionTarget = { nullptr };
	int32_t  m_iCollisionBaseIndex = { -1 };
	bool_t   m_isBroken = { false };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CBreakable_Floor> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END