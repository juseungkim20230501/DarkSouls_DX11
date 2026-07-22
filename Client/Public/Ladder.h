#pragma once

#include "Client_Defines.h"
#include "GameObject.h"
#include "Interactable.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
NS_END

NS_BEGIN(Client)

class CLadder final : public CGameObject, public IInteractable
{
public:
	typedef struct tagLadderDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
		float    fHeight = { 4.f };	/* 사다리 바닥 기준 꼭대기까지의 높이 — 오르내리기 종료 판정에 사용 */
	} LADDER_DESC;

private:
	CLadder(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CLadder();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	f32_t Get_Height() const { return m_fHeight; }
	void Set_Height(f32_t fHeight) { m_fHeight = fHeight; }
	vector_t Get_BottomPosition() const { return m_pTransformCom->Get_State(STATE::POSITION); }
	vector_t Get_TopPosition() const { return m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, m_fHeight, 0.f, 0.f); }

public:
	virtual f32_t Get_InteractRange() const override { return 1.5f; }
	virtual void  Interact(CPlayer& player) override;
	virtual const wchar_t* Get_InteractText(const CPlayer& player) const override;

private:
	shared_ptr<CShader>            m_pShaderCom = { nullptr };
	shared_ptr<CModel>             m_pModelCom = { nullptr };
	f32_t                          m_fHeight = { 3.f };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CLadder> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END