#pragma once

#include "Client_Defines.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
NS_END

NS_BEGIN(Client)

class CLeg_Player final : public CPartObject
{
public:
	typedef struct tagLegDesc : public CPartObject::PARTOBJECT_DESC
	{
		const uint32_t* pParentState = {};
	}LEG_DESC;

private:
	CLeg_Player(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CLeg_Player();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	vector_t Get_RootMotionDelta() const { return XMLoadFloat4(&m_vRootMotionDelta); }
	vector_t Get_RootMotionRotationDelta() const { return XMLoadFloat4(&m_vRootMotionRotationDelta); }
	f32_t Get_Animation_Progress() const;

private:
	shared_ptr<CShader>	m_pShaderCom = { nullptr };
	shared_ptr<CModel> m_pModelCom = { nullptr };
	const uint32_t* m_pParentState = { nullptr };
	float4_t m_vRootMotionDelta = {};
	float4_t m_vRootMotionRotationDelta = { 0.f, 0.f, 0.f, 1.f };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CLeg_Player> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END