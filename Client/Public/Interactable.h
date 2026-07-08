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
};

NS_END
