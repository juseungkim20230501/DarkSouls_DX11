#include "Item.h"

#include "GameInstance.h"
#include "Player.h"
#include "Inventory.h"
#include "VFX_Particle.h"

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

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (pArg)
	{
		const ITEM_DESC* pDesc = static_cast<const ITEM_DESC*>(pArg);

		m_eItemID = pDesc->eItemID;
		m_iCount = pDesc->iCount;
		Set_Color(pDesc->vColor);

		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	return S_OK;
}

void CItem::Priority_Update(f32_t fTimeDelta)
{
}

void CItem::Update(f32_t fTimeDelta)
{
	m_pVFXCom->Update(fTimeDelta, 20.f);
}

void CItem::Late_Update(f32_t fTimeDelta)
{
	CGameInstance::Get().Add_RenderObject(RENDERGROUP::NONLIGHT, static_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CItem::Render()
{
	return m_pVFXCom->Render(m_pTransformCom);
}

HRESULT CItem::Ready_Components()
{
	CVFX_Particle::VFX_PARTICLE_DESC VFXDesc{};
	VFXDesc.iPrototypeLevelIndex = ETOUI(LEVEL::GAMEPLAY);
	VFXDesc.strShaderPrototypeTag = TEXT("Prototype_Component_Shader_VtxInstanceParticlePoint");
	VFXDesc.Layers =
	{
		{ TEXT("Prototype_Component_Texture_Glow"),   TEXT("Prototype_Component_VIBuffer_Instance_Point_Glow") },
		{ TEXT("Prototype_Component_Texture_Glow_2"), TEXT("Prototype_Component_VIBuffer_Instance_Point_Glow_2") },
		{ TEXT("Prototype_Component_Texture_Glow_3"), TEXT("Prototype_Component_VIBuffer_Instance_Point_Glow_3") },
	};

	m_pVFXCom = CVFX_Particle::Create(VFXDesc);
	if (!m_pVFXCom)
		return E_FAIL;

	return S_OK;
}

void CItem::Set_Color(float4_t vColor)
{
	m_pVFXCom->Set_Color(vColor);
}

void CItem::Interact(CPlayer& player)
{
	player.Get_Inventory()->Add_Item(m_eItemID, m_iCount);
	player.Enter_ItemPickup();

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
