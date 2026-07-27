#pragma once

#include "Shader.h"
#include "Model.h"
#include "Texture.h"
#include "Collider.h"
#include "Transform.h"
#include "Navigation.h"
#include "Collision.h"
#include "VIBuffer_Rect.h"
#include "VIBuffer_Terrain.h"
#include "VIBuffer_Instance_Point.h"

NS_BEGIN(Engine)

class CPrototype_Manager final
{
private:
	CPrototype_Manager();

public:
	~CPrototype_Manager();

public:
	HRESULT Initialize(uint32_t iNumLevels);
	HRESULT Add_Prototype(uint32_t iLevelIndex, const wstring_t& strPrototypeTag, unique_ptr<CPrototype> pPrototype);
	shared_ptr<CPrototype> Clone_Prototype(uint32_t iLevelIndex, const wstring_t& strPrototypeTag, void* pArg);
	HRESULT Clear(uint32_t iClearLevelID);

private:
	uint32_t m_iNumLevels = {};

private:
	unique_ptr<map<const wstring_t, unique_ptr<CPrototype>>[]> m_pPrototypes = { nullptr };
	typedef map<const wstring_t, unique_ptr<CPrototype>> PROTOTYPES;

private:
	CPrototype* Find_Prototype(uint32_t iLevelIndex, const wstring_t& strPrototypeTag);

public:
	static unique_ptr<CPrototype_Manager> Create(uint32_t iNumLevels);
};

NS_END