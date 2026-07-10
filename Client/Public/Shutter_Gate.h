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

class CShutter_Gate final : public CGameObject, public IInteractable
{
public:
	typedef struct tagShutterGateDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
	} SHUTTERGATE_DESC;

private:
	CShutter_Gate(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CShutter_Gate();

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

public:
	void   Apply_Transform(const SHUTTERGATE_DESC& desc);
	void   Open();
	void   Close();
	bool_t Is_Opening() const { return GATE_STATE::CLOSED_IDLE != m_eGateState; }

public:
	virtual f32_t Get_InteractRange() const override { return 1.f; }
	virtual void  Interact(CPlayer& player) override;

private:
	enum class GATE_STATE { CLOSED_IDLE, OPENING, OPEN_IDLE, CLOSING };

	shared_ptr<CShader>            m_pShaderCom = { nullptr };
	shared_ptr<CModel>             m_pModelCom = { nullptr };
	shared_ptr<CCollider>		   m_pColliderCom = { nullptr };

	GATE_STATE                      m_eGateState = { GATE_STATE::OPEN_IDLE };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();
	bool_t  Is_PlayerInTriggerZone() const;

public:
	static unique_ptr<CShutter_Gate> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END