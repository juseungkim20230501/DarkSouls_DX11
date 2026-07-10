#include "Material.h"

#include "Shader.h"

CMaterial::CMaterial(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
	: m_pDevice { pDevice }
	, m_pContext { pContext }
{
}

CMaterial::~CMaterial()
{
}

HRESULT CMaterial::Initialize(ifstream& file, const char_t* pModelFilePath)
{
	MATERIAL_HEADER MaterialHeader{};
	file.read(reinterpret_cast<char*>(&MaterialHeader), sizeof(MATERIAL_HEADER));

    char_t szDrive[MAX_PATH] = {};
    char_t szDir[MAX_PATH] = {};
    _splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDir, MAX_PATH, nullptr, 0, nullptr, 0);

    for (uint32_t i = 0; i < ETOUI(TEXTURE::END); ++i)
    {
        if ('\0' == MaterialHeader.szTexturePaths[i][0])
            continue;

        m_TexturePaths[i] = MaterialHeader.szTexturePaths[i];

        char_t szFileName[MAX_PATH] = {};
        char_t szEXT[MAX_PATH] = {};
        _splitpath_s(MaterialHeader.szTexturePaths[i], nullptr, 0, nullptr, 0, szFileName, MAX_PATH, szEXT, MAX_PATH);

        char_t szFullPath[MAX_PATH] = {};
        strcpy_s(szFullPath, szDrive);
        strcat_s(szFullPath, szDir);
        strcat_s(szFullPath, "Textures\\");
        strcat_s(szFullPath, szFileName);
        strcat_s(szFullPath, szEXT);
        
        tchar_t szTextureFilePath[MAX_PATH] = {};
        MultiByteToWideChar(CP_ACP, 0, szFullPath, -1, szTextureFilePath, MAX_PATH);

        ComPtr<ID3D11ShaderResourceView> pSRV = { nullptr };
        HRESULT hr = {};

        if (false == strcmp(szEXT, ".dds"))
            hr = CreateDDSTextureFromFile(m_pDevice.Get(), szTextureFilePath, nullptr, &pSRV);
        else if (false == strcmp(szEXT, ".tga"))
            hr = E_FAIL;
        else
            hr = CreateWICTextureFromFile(m_pDevice.Get(), szTextureFilePath, nullptr, &pSRV);

        m_Textures[i].push_back(pSRV);
    }

	return S_OK;
}

HRESULT CMaterial::Bind_Material(shared_ptr<class CShader> pShader, const char_t* pConstantName, TEXTURE eType, uint32_t iTextureIndex)
{
    if (eType < static_cast<TEXTURE>(0) ||
        eType >= TEXTURE::END ||
        iTextureIndex >= m_Textures[ETOUI(eType)].size())
        return E_FAIL;

    return pShader->Bind_Texture(pConstantName, m_Textures[ETOUI(eType)][iTextureIndex]);
}

shared_ptr<CMaterial> CMaterial::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, ifstream& file, const char_t* pModelFilePath)
{
	auto pInstance = shared_ptr<CMaterial>(new CMaterial(pDevice, pContext));

	if (FAILED(pInstance->Initialize(file, pModelFilePath)))
	{
		MSG_BOX("Failed to Created: CMaterial");
		return nullptr;
	}

	return pInstance;
}
