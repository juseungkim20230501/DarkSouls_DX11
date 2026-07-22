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

class CStone_Gate final : public CGameObject, public IInteractable
{
public:
	typedef struct tagStoneGateDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} STONEGATE_DESC;

private:
	CStone_Gate(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CStone_Gate();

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
	void   Apply_Transform(const STONEGATE_DESC& desc);
	void   Open();
	bool_t Is_Opening() const { return m_isOpening; }

public:
	virtual f32_t Get_InteractRange() const override { return 1.f; }
	virtual void  Interact(CPlayer& player) override;
	virtual const wchar_t* Get_InteractText(const CPlayer&) const override { return TEXT("연다"); }

private:
	enum class GATE_STATE { CLOSED_IDLE, OPENING, OPEN_IDLE };

	shared_ptr<CShader>            m_pShaderCom = { nullptr };
	shared_ptr<CModel>             m_pModelCom = { nullptr };
	shared_ptr<CCollider>		   m_pColliderCom = { nullptr };

	bool_t                          m_isOpening = { false };
	f32_t                           m_fEntrySide = { 0.f };
	f32_t                           m_fCloseBlendElapsed = { -1.f };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CStone_Gate> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
