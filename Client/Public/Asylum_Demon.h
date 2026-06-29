#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
class CCollision;
class CCollider;
NS_END

NS_BEGIN(Client)

class CAsylum_Demon final : public CGameObject
{
public:
	typedef struct tagAsylumDemonDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} ASYLUMDEMON_DESC;

	enum class ASYLUM_DEMON_STATE : uint32_t
	{
		IDLE = 0,
		FALL = 39,

		END
	};

private:
	CAsylum_Demon(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CAsylum_Demon();

#ifdef _DEBUG
public:
	uint32_t      Get_NumAnimations() const;
	uint32_t      Get_CurrentAnimIndex() const;
	const char_t* Get_AnimationName(uint32_t iAnimIndex) const;
	void          Set_AnimationIndex(uint32_t iAnimIndex);
#endif // _DEBUG

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	shared_ptr<CShader>     m_pShaderCom    = { nullptr };
	shared_ptr<CModel>      m_pModelCom     = { nullptr };
	shared_ptr<CCollision>  m_pCollisionCom = { nullptr };
	shared_ptr<CCollider>	m_pAttackColliderCom = { nullptr };
	shared_ptr<CCollider>	m_pHeadColliderCom = { nullptr };
	shared_ptr<CCollider>	m_pBodyColliderCom = { nullptr };

private:
	ASYLUM_DEMON_STATE m_eState = { ASYLUM_DEMON_STATE::END };

private:
	void Update_Ground();
	void Update_Collider();

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	void Set_CollisionCom(shared_ptr<CCollision> pCollision) { m_pCollisionCom = pCollision; }

public:
	static unique_ptr<CAsylum_Demon> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END