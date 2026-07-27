#pragma once

#include "Client_Defines.h"

NS_BEGIN(Client)

class CPlayer;

class IInteractable
{
public:
	virtual ~IInteractable() = default;
	virtual f32_t Get_InteractRange() const PURE;
	virtual void  Interact(CPlayer& player) PURE;
	virtual const wchar_t* Get_InteractText(const CPlayer&) const { return nullptr; }
};

NS_END
