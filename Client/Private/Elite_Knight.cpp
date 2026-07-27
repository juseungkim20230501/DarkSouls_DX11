#include "Elite_Knight.h"
#include "GameInstance.h"

#include "Body_Player.h"
#include "Head_Player.h"
#include "Arm_Player.h"
#include "Leg_Player.h"

#include "Player.h"
#include "Inventory.h"
#include "Text.h"

namespace
{
	typedef struct tagDialogueLine
	{
		const wchar_t* pText;
		const wchar_t* pVoiceTag;
		ITEM_ID        eGiveItem;
		int32_t        iGiveCount;
	} DIALOGUE_LINE;

	const DIALOGUE_LINE g_EliteKnightDialogue[] = {
		{ TEXT("너는... 망자가 아니구나"),                  TEXT("Voice_Oscar_0"), ITEM_ID::END,              0 },
		{ TEXT("다행이다..."),                              TEXT("Voice_Oscar_1"), ITEM_ID::END,              0 },
		{ TEXT("난 이제 틀렸어..."),                        TEXT("Voice_Oscar_2"), ITEM_ID::END,              0 },
		{ TEXT("곧 죽을 거야. 그러면 분별력을 잃겠지..."),  TEXT("Voice_Oscar_3"), ITEM_ID::END,              0 },
		{ TEXT("나 대신 불사의 사명을 완수해줘"),           TEXT("Voice_Oscar_4"), ITEM_ID::END,              0 },
		{ TEXT("이걸 가지고 가. 에스트 병이야"),            TEXT("Voice_Oscar_5"), ITEM_ID::END,              0 },
		{ nullptr,                                          nullptr,               ITEM_ID::ESTUS_FLASK,      5 },
		{ TEXT("그리고 이것도"),                            TEXT("Voice_Oscar_6"), ITEM_ID::END,              0 },
		{ nullptr,                                          nullptr,               ITEM_ID::KEY_SECOND_FLOOR, 1 },
		{ TEXT("이제 됐으니 잘가라"),                       TEXT("Voice_Oscar_7"), ITEM_ID::END,              0 },
	};

	constexpr f32_t fDialogueBreakDistance = 0.5f;
}

CElite_Knight::CElite_Knight(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CElite_Knight::~CElite_Knight()
{
}

HRESULT CElite_Knight::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CElite_Knight::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	if (FAILED(Ready_PartObjects()))
		return E_FAIL;

	if (pArg)
	{
		const ELITEKNIGHT_DESC* pDesc = static_cast<const ELITEKNIGHT_DESC*>(pArg);

		m_pTransformCom->Scale(pDesc->vScale.x, pDesc->vScale.y, pDesc->vScale.z);
		m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), pDesc->fRotation);
		m_pTransformCom->Set_State(STATE::POSITION,
			XMVectorSet(pDesc->vPosition.x, pDesc->vPosition.y, pDesc->vPosition.z, 1.f));
	}

	m_iState = ETOUI(CPlayer::PLAYER_STATE::NPC_KNIGHT_IDLE);

	return S_OK;
}

void CElite_Knight::Priority_Update(f32_t fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

	CGameInstance::Get().Add_Collider(m_pTransformCom, m_pColliderCom->Get_HorizontalRadius(), m_pColliderCom->Get_VerticalHalfHeight());
}

void CElite_Knight::Update(f32_t fTimeDelta)
{
	__super::Update(fTimeDelta);

	if (m_pDialogueText)
		m_pDialogueText->Update(fTimeDelta);

	if (m_bTalking && m_pPlayerTransformCom &&
		m_pTransformCom->Compute_DistanceToTarget(m_pPlayerTransformCom) > Get_InteractRange() + fDialogueBreakDistance)
		Close_Dialogue();
}

void CElite_Knight::Late_Update(f32_t fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

	if (m_pDialogueText)
		m_pDialogueText->Late_Update(fTimeDelta);
}

HRESULT CElite_Knight::Render()
{
	return S_OK;
}

void CElite_Knight::Interact(CPlayer& player)
{
	if (!m_bTalking)
	{
		m_bTalking = true;
		m_iDialogueIndex = m_bDialogueDone ? static_cast<int32_t>(_countof(g_EliteKnightDialogue)) - 1 : 0;
		m_pPlayerTransformCom = player.Get_Transform();
		Show_DialogueLine(player);
		return;
	}

	if (++m_iDialogueIndex >= static_cast<int32_t>(_countof(g_EliteKnightDialogue)))
	{
		m_bDialogueDone = true;
		Close_Dialogue();
		return;
	}

	Show_DialogueLine(player);
}

void CElite_Knight::Show_DialogueLine(CPlayer& player)
{
	const DIALOGUE_LINE& Line = g_EliteKnightDialogue[m_iDialogueIndex];

	m_pDialogueText->Set_Text(Line.pText ? Line.pText : TEXT(""));

	if (m_pCurrentVoiceTag)
		CGameInstance::Get().Stop_Sound(m_pCurrentVoiceTag);

	if (Line.pVoiceTag)
		CGameInstance::Get().Play_Sound(Line.pVoiceTag, 0.9f);

	m_pCurrentVoiceTag = Line.pVoiceTag;

	if (ITEM_ID::END == Line.eGiveItem)
		return;

	bool_t& bGiven = (ITEM_ID::ESTUS_FLASK == Line.eGiveItem) ? m_bGaveEstus : m_bGaveKey;
	if (bGiven)
		return;

	bGiven = true;
	player.Get_Inventory()->Add_Item(Line.eGiveItem, Line.iGiveCount);
	player.Show_ItemGain(Line.eGiveItem, Line.iGiveCount);
}

void CElite_Knight::Close_Dialogue()
{
	m_bTalking = false;
	m_pDialogueText->Set_Text(TEXT(""));

	if (m_pCurrentVoiceTag)
	{
		CGameInstance::Get().Stop_Sound(m_pCurrentVoiceTag);
		m_pCurrentVoiceTag = nullptr;
	}
}

HRESULT CElite_Knight::Ready_PartObjects()
{
	CBody_Player::BODY_DESC			Body_Desc{};
	Body_Desc.pParentMatrix = m_pTransformCom->Get_WorldMatrixPtr();
	Body_Desc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Body_Player"),
		TEXT("Part_Body"), &Body_Desc)))
		return E_FAIL;

	CHead_Player::HEAD_DESC			Head_Desc{};
	Head_Desc.pParentMatrix = m_pTransformCom->Get_WorldMatrixPtr();
	Head_Desc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Head_Player"),
		TEXT("Part_Head"), &Head_Desc)))
		return E_FAIL;

	CArm_Player::ARM_DESC			Arm_Desc{};
	Arm_Desc.pParentMatrix = m_pTransformCom->Get_WorldMatrixPtr();
	Arm_Desc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Arm_Player"),
		TEXT("Part_Arm"), &Arm_Desc)))
		return E_FAIL;

	CLeg_Player::LEG_DESC			Leg_Desc{};
	Leg_Desc.pParentMatrix = m_pTransformCom->Get_WorldMatrixPtr();
	Leg_Desc.pParentState = &m_iState;

	if (FAILED(__super::Add_PartObject(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Leg_Player"),
		TEXT("Part_Leg"), &Leg_Desc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CElite_Knight::Ready_Components()
{
	/* For. Com_Collider_AABB */
	CBounding_AABB::BOUNDING_AABB_DESC AABBDesc{};
	AABBDesc.vSize = float3_t(1.8f, 0.5f, 0.5f);
	AABBDesc.vCenter = float3_t(0.f, AABBDesc.vSize.y * 0.5f, 0.f);

	if (FAILED(__super::Add_Component(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider_AABB"), m_pColliderCom, &AABBDesc)))
		return E_FAIL;

	CText::TEXT_DESC TextDesc{};
	TextDesc.fX = 640.f;
	TextDesc.fY = 620.f;
	TextDesc.fScale = 0.7f;
	TextDesc.bCentered = true;

	m_pDialogueText = dynamic_pointer_cast<CText>(CGameInstance::Get().Clone_Prototype(
		ETOUI(LEVEL::STATIC), TEXT("Prototype_GameObject_Text"), &TextDesc));

	if (!m_pDialogueText)
		return E_FAIL;

	return S_OK;
}

unique_ptr<CElite_Knight> CElite_Knight::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
	auto pInstance = unique_ptr<CElite_Knight>(new CElite_Knight(pDevice, pContext));

	if (FAILED(pInstance->Initialize_Prototype()))
		MSG_BOX("Failed to Created: CElite_Knight");

	return move(pInstance);
}

shared_ptr<CPrototype> CElite_Knight::Clone(void* pArg)
{
	auto pInstance = shared_ptr<CElite_Knight>(new CElite_Knight(*this));

	if (FAILED(pInstance->Initialize(pArg)))
		MSG_BOX("Failed to Cloned: CElite_Knight");

	return pInstance;
}
