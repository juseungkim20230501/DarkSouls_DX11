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

class CCell_Gate final : public CGameObject, public IInteractable
{
public:
	typedef struct tagCellGateDesc : public CGameObject::GAMEOBJECT_DESC
	{
		float3_t vPosition = {};
		float    fRotation = {};
		float3_t vScale = { 1.f, 1.f, 1.f };
		bool_t   bMirrored = { false };	/* true면 힌지/열리는 방향을 좌우로 반전 */
	} CELLGATE_DESC;

private:
	CCell_Gate(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CCell_Gate();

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
	bool_t Is_Mirrored() const { return m_isMirrored; }
	void   Set_Mirrored(bool_t isMirrored);
	void   Apply_Transform(const CELLGATE_DESC& desc);
	void   Open();
	bool_t Is_Opening() const { return m_isOpening; }

public:
	virtual f32_t Get_InteractRange() const override { return 1.5f; }
	virtual void  Interact(CPlayer& player) override;
	virtual const wchar_t* Get_InteractText(const CPlayer&) const override { return TEXT("연다"); }

private:
	shared_ptr<CShader>            m_pShaderCom = { nullptr };
	shared_ptr<CModel>             m_pModelCom = { nullptr };
	shared_ptr<CCollider>		   m_pColliderCom = { nullptr };

	bool_t                          m_isMirrored = { false };
	bool_t                          m_isOpening = { false };
	ComPtr<ID3D11RasterizerState>   m_pRS_CullFront = { nullptr };

private:
	HRESULT Ready_Components();
	HRESULT Ready_RasterizerState();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CCell_Gate> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END