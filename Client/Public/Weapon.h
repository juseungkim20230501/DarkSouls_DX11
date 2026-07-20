#pragma once

#include "Client_Defines.h"
#include "PartObject.h"
#include "Bounding_Sphere.h"

NS_BEGIN(Engine)
class CShader;
class CModel;
NS_END

NS_BEGIN(Client)

class CWeapon final : public CPartObject
{
public:
	typedef struct tagWeaponDesc : public CPartObject::PARTOBJECT_DESC
	{
		shared_ptr<CModel>	pSocketModel;
		const uint32_t* pParentState = {};
		ITEM_ID eWeaponID = { ITEM_ID::STRAIGHT_SWORD_HILT };
	}WEAPON_DESC;

private:
	CWeapon(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CWeapon();

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	HRESULT Change_Weapon(ITEM_ID eWeaponID);

private:
	shared_ptr<CShader>	m_pShaderCom = { nullptr };
	shared_ptr<CModel> m_pModelCom = { nullptr };
	const uint32_t* m_pParentState = { nullptr };
	shared_ptr<CModel> m_pSocketModelCom = { nullptr };
	shared_ptr<CCollider> m_pColliderCom = { nullptr };
	ITEM_ID m_eWeaponID = { ITEM_ID::STRAIGHT_SWORD_HILT };

private:
	HRESULT Ready_Components();
	HRESULT Bind_ShaderResources();
	static const wchar_t* Get_ModelPrototypeTag(ITEM_ID eWeaponID);
	static CBounding_Sphere::BOUNDING_SPHERE_DESC Get_ColliderDesc(ITEM_ID eWeaponID);

public:
	static unique_ptr<CWeapon> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END