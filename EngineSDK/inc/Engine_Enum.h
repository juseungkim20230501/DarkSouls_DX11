#ifndef Engine_Enum_h__
#define Engine_Enum_h__

namespace Engine
{
	enum class WINMODE { FULL, WIN, END };

	enum class RENDERGROUP { PRIORITY, NONBLEND, NONLIGHT, BLEND, UI, END };

	enum class STATE { RIGHT, UP, LOOK, POSITION, END };

	enum class D3DTS { VIEW, PROJ, END };

	enum class DIM { LB, RB, WHEEL, END };

	enum class DIMM { X, Y, WHEEL, END };

	enum class LIGHT { DIRECTIONAL, POINT, END };

	enum class MODEL { NONANIM, ANIM, MAP, END };

	enum class TEXTURE { DIFFUSE, NORMAL, SPECULAR, LIGHTMAP, DIFFUSE2, NORMAL2, SPECULAR2, END };

	enum class POINT { A, B, C, END };

	enum class LINE { AB, BC, CA, END };

	enum class CELLFLAG { DEFAULT, EXIT, FLOOR_BENEATH_WALL, WALL, DOOR, LADDER, DEGENERATE, LARGE_SPACE, BLOCK_EXIT, END };

	enum class COLLIDER { AABB, OBB, SPHERE, END };

	enum class DEFERRED { DEBUG, DIRECTIONAL, POINT, COMBINED, END };
}
#endif // Engine_Enum_h__
