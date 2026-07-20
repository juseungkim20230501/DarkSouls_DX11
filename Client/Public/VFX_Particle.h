#pragma once

#include "Client_Defines.h"
#include "Engine_Defines.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CTransform;
class CVIBuffer_Instance_Point;
NS_END

NS_BEGIN(Client)

class CVFX_Particle final
{
public:
	typedef struct tagVFXLayerDesc
	{
		wstring_t strTexturePrototypeTag;
		wstring_t strBufferPrototypeTag;
	} VFX_LAYER_DESC;

	typedef struct tagVFXParticleDesc
	{
		uint32_t               iPrototypeLevelIndex = {};
		wstring_t              strShaderPrototypeTag;
		vector<VFX_LAYER_DESC> Layers;
	} VFX_PARTICLE_DESC;

private:
	typedef struct tagLayer
	{
		shared_ptr<CTexture>                 pTextureCom;
		shared_ptr<CVIBuffer_Instance_Point>  pVIBufferCom;
	} LAYER;

private:
	CVFX_Particle();

public:
	~CVFX_Particle();

private:
	HRESULT Initialize(const VFX_PARTICLE_DESC& desc);

public:
	void    Update(f32_t fTimeDelta, f32_t fDegreePerSec);
	HRESULT Render(shared_ptr<CTransform> pOwnerTransform);

public:
	void Set_Color(float4_t vColor) { m_vColor = vColor; }

private:
	shared_ptr<CShader> m_pShaderCom = { nullptr };
	vector<LAYER>       m_Layers;

	float4_t m_vColor = { 1.f, 1.f, 1.f, 1.f };

public:
	static unique_ptr<CVFX_Particle> Create(const VFX_PARTICLE_DESC& desc);
};

NS_END
