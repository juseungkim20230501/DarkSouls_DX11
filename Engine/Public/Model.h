#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CModel final : public CComponent
{
private:
	CModel(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
	CModel(const CModel& Prototype);

public:
	virtual ~CModel();

public:
	virtual HRESULT Initialize_Prototype(const char_t* pModelFilePath, fmatrix_t PreTransformMatrix);
	virtual HRESULT Initialize(void* pArg) override;

public:
	HRESULT Render();

private:
	MODEL m_eType = { MODEL::END };
	uint32_t m_iNumMeshes = {};
	vector<shared_ptr<class CMesh>> m_Meshes = {};
	float4x4_t m_PreTransformMatrix = {};

private:
	HRESULT Ready_Meshes(ifstream& file);

public:
	static unique_ptr<CModel> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
