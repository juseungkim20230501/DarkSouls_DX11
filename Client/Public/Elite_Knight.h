#pragma once

#include "Client_Defines.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
class CCollision;
class CCollider;
NS_END

NS_BEGIN(Client)

class CElite_Knight final : public CContainerObject
{
public:
	typedef struct tagEliteKnightDesc : public CContainerObject::CONTAINEROBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale    = { 1.f, 1.f, 1.f };
	} ELITEKNIGHT_DESC;

private:
	CElite_Knight(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CElite_Knight();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	uint32_t m_iState = {};

private:
	shared_ptr<CCollision> m_pCollisionCom = { nullptr };
	shared_ptr<CCollider> m_pColliderCom = { nullptr };

private:
	HRESULT Ready_PartObjects();
	HRESULT Ready_Components();

public:
	void Set_CollisionCom(shared_ptr<CCollision> pCollision) { m_pCollisionCom = pCollision; }

public:
	static unique_ptr<CElite_Knight> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END