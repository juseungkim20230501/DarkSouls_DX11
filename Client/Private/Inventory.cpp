#include "Inventory.h"

#include "GameInstance.h"

CInventory::CInventory()
{
}

CInventory::~CInventory()
{
}

void CInventory::Add_Item(ITEM_ID eItemID, int32_t iCount)
{
	for (auto& Slot : m_Items)
	{
		if (Slot.eItemID == eItemID)
		{
			Slot.iCount += iCount;
			return;
		}
	}

	CGameInstance::Get().Play_Sound(TEXT("SE_ITEMGET"), 0.5f);

	m_Items.push_back(ITEM_SLOT{ eItemID, iCount });
}

void CInventory::Remove_Item(ITEM_ID eItemID, int32_t iCount)
{
	for (auto iter = m_Items.begin(); iter != m_Items.end(); ++iter)
	{
		if (iter->eItemID != eItemID)
			continue;

		iter->iCount -= iCount;

		if (iter->iCount <= 0)
			m_Items.erase(iter);

		return;
	}
}

bool_t CInventory::Has_Item(ITEM_ID eItemID) const
{
	for (const auto& Slot : m_Items)
	{
		if (Slot.eItemID == eItemID)
			return true;
	}

	return false;
}

int32_t CInventory::Get_Count(ITEM_ID eItemID) const
{
	for (const auto& Slot : m_Items)
	{
		if (Slot.eItemID == eItemID)
			return Slot.iCount;
	}

	return 0;
}

unique_ptr<CInventory> CInventory::Create()
{
	return unique_ptr<CInventory>(new CInventory);
}
