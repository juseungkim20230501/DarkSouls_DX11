#ifndef Engine_Struct_h__
#define Engine_Struct_h__

#include "Engine_Typedef.h"

namespace Engine
{
	typedef struct tagEngineDesc
	{
		HWND hWnd = {};
		WINMODE eWinMode = { WINMODE::END };
		uint32_t iNumLevels = {};
		uint32_t iWinSizeX{}, iWinSizeY{};
	} ENGINE_DESC;

	typedef struct tagVertexPositionTexCoord
	{
		XMFLOAT3 vPosition;
		XMFLOAT2 vTexcoord;
	} VTXTEX;
}


#endif // Engine_Struct_h__
