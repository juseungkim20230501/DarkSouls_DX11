#pragma once

#include "Client_Defines.h"
#include "GameObject.h"
#include "Bounding_Sphere.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
class CCollider;
class CCollision;
NS_END

NS_BEGIN(Client)

/* Hollow 궁수용 화살 발사체. 발사할 때마다 만들지 않고, 활을 든 CHollow가 미리 만들어둔 인스턴스를 재사용함(풀 소유는 CHollow 쪽). */
class CArrow final : public CGameObject
{
public:
	typedef struct tagArrowDesc : public CGameObject::GAMEOBJECT_DESC
	{
	} ARROW_DESC;

private:
	CArrow(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CArrow();

public:
	void   Set_CollisionCom(shared_ptr<CCollision> pCollision) { m_pCollisionCom = pCollision; }
	bool_t Is_Active() const { return m_isActive; }
	void   Fire(fvector_t vStartPos, fvector_t vTargetPos, f32_t fDamage);

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	shared_ptr<CShader>    m_pShaderCom    = { nullptr };
	shared_ptr<CModel>     m_pModelCom     = { nullptr };
	shared_ptr<CCollider>  m_pColliderCom  = { nullptr };
	shared_ptr<CCollision> m_pCollisionCom = { nullptr };

private:
	bool_t   m_isActive   = { false };
	float3_t m_vDirection = {};
	f32_t    m_fDamage    = { 0.f };
	f32_t    m_fLifeTime  = { 0.f };

private:
	void Deactivate();

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CArrow> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
