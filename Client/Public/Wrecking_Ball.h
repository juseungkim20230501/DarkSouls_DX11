#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
class CCollider;
NS_END

NS_BEGIN(Client)

class CWrecking_Ball final : public CGameObject
{
public:
	typedef struct tagWreckingBallDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} WRECKINGBALL_DESC;

private:
	CWrecking_Ball(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CWrecking_Ball();

public:
	uint32_t      Get_NumAnimations() const;
	uint32_t      Get_CurrentAnimIndex() const;
	const char_t* Get_AnimationName(uint32_t iAnimIndex) const;
	void          Set_AnimationIndex(uint32_t iAnimIndex);

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Set_CollisionTarget(shared_ptr<CCollision> pCollision);
	void Play();

private:
	shared_ptr<CShader>            m_pShaderCom = { nullptr };
	shared_ptr<CModel>             m_pModelCom = { nullptr };
	shared_ptr<CCollider>		   m_pColliderCom = { nullptr };
	bool_t                          m_isPlaying = { false };
	uint32_t                        m_iRoundHandle = { 0 };		/* round 루프 사운드 핸들 (볼 따라다님) */
	bool_t                          m_bHitPlayed = { false };	/* 이번 스윙에서 벽 충돌음 재생 여부 */
	f32_t                           m_fPrevProgress = { -1.f };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();
	bool_t  Is_PlayerNearby() const;

public:
	static unique_ptr<CWrecking_Ball> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;

};

NS_END