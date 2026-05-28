#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
NS_END

NS_BEGIN(Client)

class CMap final : public CGameObject
{
public:
	typedef struct tagMapDesc : public CGameObject::GAMEOBJECT_DESC
	{
		wstring_t strModelPrototypeTag = {};
	} MAP_DESC;

private:
	CMap(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CMap();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	shared_ptr<CModel>  m_pModelCom  = { nullptr };

private:
	HRESULT Ready_Components(const wstring_t& strModelPrototypeTag);
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CMap> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
