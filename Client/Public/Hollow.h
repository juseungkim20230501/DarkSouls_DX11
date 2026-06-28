#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
NS_END

NS_BEGIN(Client)

class CHollow final : public CGameObject
{
public:
	enum class VARIANT { KNIFE, CLUB, BOW };

	typedef struct tagHollowDesc : public CGameObject::GAMEOBJECT_DESC
	{
		VARIANT  eVariant   = { VARIANT::CLUB };
		float3_t vPosition  = {};
		float    fRotation  = {};
		float3_t vScale     = { 1.f, 1.f, 1.f };
	} HOLLOW_DESC;

private:
	CHollow(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CHollow();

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

private:
	shared_ptr<CShader>	m_pShaderCom = { nullptr };
	shared_ptr<CModel>  m_pModelCom  = { nullptr };
	uint32_t            m_iMeshMask  = { 0xFFFFFFFF };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();

public:
	static unique_ptr<CHollow> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;

};

NS_END