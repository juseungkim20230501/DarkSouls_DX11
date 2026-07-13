#pragma once

#include "Client_Defines.h"

NS_BEGIN(Client)

class ILockOnTarget
{
public:
	virtual ~ILockOnTarget() = default;
	virtual float3_t Get_LockOnPosition() PURE;
	virtual bool_t   Is_LockOnDead() const PURE;
};

NS_END
