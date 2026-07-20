#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CMaterial
{
private:
	CMaterial(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);

public:
	~CMaterial();

public:
	HRESULT Initialize(ifstream& file, const char_t* pModelFilePath, MODEL eType);
	HRESULT Bind_Material(shared_ptr<class CShader> pShader, const char_t* pConstantName, TEXTURE eType, uint32_t iTextureIndex);

	/* bin에 기록된 원본 텍스처 파일명 (없으면 빈 문자열) */
	const string& Get_TexturePath(TEXTURE eType) const { return m_TexturePaths[ETOUI(eType)]; }

private:
	ComPtr<ID3D11Device> m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext> m_pContext = { nullptr };

	vector<ComPtr<ID3D11ShaderResourceView>> m_Textures[ETOUI(TEXTURE::END)];
	string m_TexturePaths[ETOUI(TEXTURE::END)];

public:
	static shared_ptr<CMaterial> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, ifstream& file, const char_t* pModelFilePath, MODEL eType);
};

NS_END