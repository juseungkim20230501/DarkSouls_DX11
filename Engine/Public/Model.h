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
	uint32_t Get_NumMeshes() const { return m_iNumMeshes; }

public:
	virtual HRESULT Initialize_Prototype(const char_t* pModelFilePath, fmatrix_t PreTransformMatrix);
	virtual HRESULT Initialize(void* pArg) override;

public:
	HRESULT Render(uint32_t iMeshIndex);
	HRESULT Bind_Material(shared_ptr<class CShader> pShader, const char_t* pConstantName, uint32_t iMeshIndex, TEXTURE eType, uint32_t iTextureIndex = 0);

private:
	MODEL m_eType = { MODEL::END };
	uint32_t m_iNumMeshes = {};
	vector<shared_ptr<class CMesh>> m_Meshes = {};
	float4x4_t m_PreTransformMatrix = {};

	uint32_t m_iNumMaterials = {};
	vector<shared_ptr<class CMaterial>> m_Materials;

private:
	HRESULT Ready_Meshes(ifstream& file);
	HRESULT Ready_Materials(ifstream& file, const char_t* pModelFilePath);

public:
	static unique_ptr<CModel> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const char_t* pModelFilePath, fmatrix_t PreTransformMatrix);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
