#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CTransform;

class CCollision_Manager final
{
private:
	CCollision_Manager();

public:
	~CCollision_Manager();

public:
	/* Priority_Update 단계에서 호출 — "나 지금 여기 있음"을 등록. 전체 오브젝트가 다 등록해야 Update 단계에서 정확히 조회 가능 */
	void   Add_Collider(shared_ptr<CTransform> pTransformCom, f32_t fRadius);

	/* Update 단계(이동 계산 시점)에서 호출 — vProposedPos로 이동하면 자신을 제외한 등록된 오브젝트와 겹치는지 조회 */
	bool_t Check_Collision(const shared_ptr<CTransform>& pSelfTransformCom, fvector_t vProposedPos, f32_t fSelfRadius);

	void   Clear();

private:
	typedef struct tagColliderEntry
	{
		shared_ptr<CTransform> pTransformCom;
		f32_t                  fRadius = {};
	} COLLIDER_ENTRY;

	vector<COLLIDER_ENTRY> m_Colliders;

public:
	static unique_ptr<CCollision_Manager> Create();
};

NS_END
