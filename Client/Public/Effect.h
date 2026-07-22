#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Client)

/* 이펙트 공통 베이스.
   - 레이어(Layer_Effect)에 등록되어 스스로 갱신/렌더되고, 수명이 다하면 Set_Dead로 스스로 제거된다.
   - 오너는 weak_ptr로만 참조한다. 오너가 사라져도 이펙트는 소유권 문제 없이 마지막 위치에서 마무리된다. */
class CEffect abstract : public CGameObject
{
public:
	typedef struct tagEffectDesc : public CGameObject::GAMEOBJECT_DESC
	{
		weak_ptr<CTransform> pOwnerTransform;	/* 부착 대상 (비어 있으면 월드 고정) */
		float3_t             vOffset = {};		/* 오너 로컬 기준 오프셋 */
	} EFFECT_DESC;

protected:
	CEffect(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	virtual ~CEffect();

public:
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;

protected:
	void Follow_Owner();	/* 오너가 살아 있으면 위치 추종, 없으면 현재 위치 유지 */

protected:
	weak_ptr<CTransform> m_pOwnerTransform;
	float3_t             m_vOffset = {};
	bool_t               m_hasOwner = { false };	/* 부착형으로 생성됐는지 (오너 소멸 판정용) */
};

NS_END
