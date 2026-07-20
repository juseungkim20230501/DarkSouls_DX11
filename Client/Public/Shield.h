#pragma once

#include "Client_Defines.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
class CCollider;
NS_END

class CShield final : public CPartObject
{
public:
	typedef struct tagShiledDesc : public CPartObject::PARTOBJECT_DESC
	{
		shared_ptr<CModel>	pSocketModel;
		const uint32_t* pParentState = {};
		const bool_t* pIsEquipped = {};
	}SHIELD_DESC;

private:
	CShield(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CShield();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	shared_ptr<CShader>	m_pShaderCom = { nullptr };
	shared_ptr<CModel> m_pModelCom = { nullptr };
	const uint32_t* m_pParentState = { nullptr };
	shared_ptr<CModel> m_pSocketModelCom = { nullptr };
	shared_ptr<CCollider> m_pColliderCom = { nullptr };
	const bool_t* m_pIsEquipped = { nullptr };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CShield> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

