#pragma once

#include "Client_Defines.h"
#include "Engine_Defines.h"

NS_BEGIN(Client)

class CInventory final
{
private:
	typedef struct tagItemSlot
	{
		ITEM_ID eItemID = {};
		int32_t iCount = {};
	} ITEM_SLOT;

private:
	CInventory();

public:
	~CInventory();

public:
	void Add_Item(ITEM_ID eItemID, int32_t iCount = 1);
	void Remove_Item(ITEM_ID eItemID, int32_t iCount = 1);
	bool_t Has_Item(ITEM_ID eItemID) const;
	int32_t Get_Count(ITEM_ID eItemID) const;

private:
	vector<ITEM_SLOT> m_Items;

public:
	static unique_ptr<CInventory> Create();
};

NS_END