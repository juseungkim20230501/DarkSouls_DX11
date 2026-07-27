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

class CBig_Gate final : public CGameObject, public IInteractable
{
public:
	typedef struct tagBigGateDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} BIGGATE_DESC;

private:
	CBig_Gate(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CBig_Gate();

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
	void   Apply_Transform(const BIGGATE_DESC& desc);
	void   Open();
	void   Close();
	bool_t Is_Opening() const { return m_isOpening; }

public:
	virtual f32_t Get_InteractRange() const override { return 1.f; }
	virtual void  Interact(CPlayer& player) override;
	virtual const wchar_t* Get_InteractText(const CPlayer&) const override { return TEXT("연다"); }

private:
	enum class GATE_STATE { CLOSED_IDLE, OPENING };

	shared_ptr<CShader>            m_pShaderCom = { nullptr };
	shared_ptr<CModel>             m_pModelCom = { nullptr };
	shared_ptr<CCollider>		   m_pColliderCom = { nullptr };

	bool_t                          m_isOpening = { false };
	f32_t                           m_fEntrySide = { 0.f };
	f32_t                           m_fCloseBlendElapsed = { -1.f };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();
	bool_t  Has_PlayerPassedThrough() const;

public:
	static unique_ptr<CBig_Gate> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END