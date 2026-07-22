#include "Item.h"

#include "GameInstance.h"
#include "Player.h"
#include "Inventory.h"
#include "Effect_Particle.h"

CItem::CItem(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CGameObject { pDevice, pContext }
{
}

CItem::~CItem()
{
}

HRESULT CItem::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CItem::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (pArg)
	{
		const ITEM_DESC* pDesc = static_cast<const ITEM_DESC*>(pArg);

		m_eItemID = pDesc->eItemID;
		m_iCount = pDesc->iCount;

		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	if (FAILED(Ready_Effect()))
		return E_FAIL;

	if (pArg)
		Set_Color(static_cast<const ITEM_DESC*>(pArg)->vColor);

	return S_OK;
}

void CItem::Priority_Update(f32_t fTimeDelta)
{
}

void CItem::Update(f32_t fTimeDelta)
{
}

void CItem::Late_Update(f32_t fTimeDelta)
{
}

HRESULT CItem::Render()
{
	return S_OK;
}

HRESULT CItem::Ready_Effect()
{
	CEffect_Particle::PARTICLE_DESC Desc{};
	Desc.iPrototypeLevelIndex = ETOUI(LEVEL::GAMEPLAY);
	Desc.pOwnerTransform = m_pTransformCom;

	CEffect_Particle::PARTICLE_LAYER_DESC Layer{};

	/* 중앙의 큰 글로우 (고정) */
	Layer.strTextureTag = TEXT("Prototype_Component_Texture_Glow");
	Layer.iNumInstances = 1;
	Layer.vSize = float2_t(0.7f, 0.7f);
	Layer.vLifeTime = float2_t(1.f, 1.f);
	Layer.isLoop = true;
	Layer.vRotSpeed = float2_t(20.f, 20.f);
	Desc.Layers.push_back(Layer);

	/* 위로 떠오르는 반짝이 */
	Layer = {};
	Layer.strTextureTag = TEXT("Prototype_Component_Texture_Glow_2");
	Layer.iNumInstances = 10;
	Layer.vSize = float2_t(0.05f, 0.1f);
	Layer.vCenter = float3_t(0.f, -0.2f, 0.f);
	Layer.vRange = float3_t(0.3f, 0.3f, 0.3f);
	Layer.vLifeTime = float2_t(1.5f, 2.f);
	Layer.vSpeed = float2_t(0.1f, 0.15f);
	Layer.isLoop = true;
	Layer.fWiggleAmount = 0.05f;
	Layer.fFadeOutRatio = 0.5f;
	Layer.vRotSpeed = float2_t(20.f, 20.f);
	Desc.Layers.push_back(Layer);

	/* 수명에 따라 커지는 글로우 */
	Layer = {};
	Layer.strTextureTag = TEXT("Prototype_Component_Texture_Glow_3");
	Layer.iNumInstances = 1;
	Layer.vSize = float2_t(0.8f, 0.8f);
	Layer.vLifeTime = float2_t(5.f, 5.f);
	Layer.isLoop = true;
	Layer.fStartScale = 0.f;
	Layer.fEndScale = 1.f;
	Layer.fFadeOutRatio = 0.2f;
	Layer.vRotSpeed = float2_t(20.f, 20.f);
	Desc.Layers.push_back(Layer);

	shared_ptr<CGameObject> pEffect = { nullptr };

	if (FAILED(CGameInstance::Get().Add_GameObject_to_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Effect_Particle"),
		ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Effect"), &Desc, &pEffect)))
		return E_FAIL;

	m_pEffect = static_pointer_cast<CEffect_Particle>(pEffect);

	return S_OK;
}

void CItem::Set_Color(float4_t vColor)
{
	m_pEffect->Set_Color(vColor);
}

const wchar_t* CItem::Get_ItemName(ITEM_ID eItemID)
{
	switch (eItemID)
	{
	case ITEM_ID::ESTUS_FLASK:         return TEXT("에스트 병");
	case ITEM_ID::KEY_START_AREA:      return TEXT("지하 감옥 열쇠");
	case ITEM_ID::KEY_BASEMENT:        return TEXT("지하실 열쇠");
	case ITEM_ID::KEY_SECOND_FLOOR:    return TEXT("수용소 2층 동쪽 열쇠");
	case ITEM_ID::STRAIGHT_SWORD_HILT: return TEXT("직검자루");
	case ITEM_ID::DRAKE_SWORD:         return TEXT("비룡의 검");
	case ITEM_ID::SPIDER_SHIELD:       return TEXT("거미의 방패");
	case ITEM_ID::ELITE_KNIGHT_HEAD:   return TEXT("상급기사의 투구");
	case ITEM_ID::ELITE_KNIGHT_BODY:   return TEXT("상급기사의 갑옷");
	case ITEM_ID::ELITE_KNIGHT_ARM:    return TEXT("상급기사의 장갑");
	case ITEM_ID::ELITE_KNIGHT_LEG:    return TEXT("상급기사의 다리갑옷");
	default:                           return TEXT("아이템");
	}
}

void CItem::Interact(CPlayer& player)
{
	player.Get_Inventory()->Add_Item(m_eItemID, m_iCount);
	player.Enter_ItemPickup();
	player.Show_ItemGain(m_eItemID, m_iCount);

	CGameInstance::Get().Remove_GameObject_from_Layer(ETOUI(LEVEL::GAMEPLAY), TEXT("Layer_Object"),
		static_pointer_cast<CGameObject>(shared_from_this()));
}

unique_ptr<CItem> CItem::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CItem>(new CItem(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CItem");

	return move(pInstance);
}

shared_ptr<CPrototype> CItem::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CItem>(new CItem(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CItem");

	return pInstance;
}
