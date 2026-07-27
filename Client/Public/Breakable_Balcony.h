#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
class CCollision;
NS_END

NS_BEGIN(Client)

class CBreakable_Balcony final : public CGameObject
{
public:
	typedef struct tagBreakableBalconyDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} BREAKABLEBALCONY_DESC;

private:
	CBreakable_Balcony(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CBreakable_Balcony();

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
	/* o8700 실측 로컬 스페이스 footprint 절반 크기 (Set_CollisionTarget과 플레이어 진입 판정이 공유) */
	static constexpr f32_t m_fHalfX = 2.3f;
	static constexpr f32_t m_fHalfZ = 1.15f;

	bool_t m_isPlayingSound = { false };

private:
	bool_t Is_PlayerOn() const;

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CBreakable_Balcony> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END