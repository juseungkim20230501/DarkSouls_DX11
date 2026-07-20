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
		bool isBlend = false;
		bool isPriorityBackground = false;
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
	bool m_isBlend = false;

	/* 산+구름 혼합 배경 모델(m9000 등): 구름 서브메쉬만 BLEND, 나머지는 라이팅 없이 PRIORITY */
	bool m_isPriorityBackground = false;
	bool m_bHasBlendMesh = false;
	vector<bool> m_IsBlendMesh;
	vector<RENDERGROUP> m_RenderQueue;

private:
	HRESULT Ready_Components(const wstring_t& strModelPrototypeTag);
	HRESULT Bind_ShaderResources();
	HRESULT Bind_MultiMaterial(uint32_t iMeshIndex);
	void Ready_BlendMeshMask();
	HRESULT Render_PriorityBackground();

public:
	static unique_ptr<CMap> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
