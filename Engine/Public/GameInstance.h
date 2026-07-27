#pragma once

#include "Prototype_Manager.h"

NS_BEGIN(Engine)

class ENGINE_DLL CGameInstance final
{
	DECLARE_SINGLETON(CGameInstance)

public:
	CGameInstance();

private:
	~CGameInstance();

public:
	float2_t Get_ViewportSize() { return m_vViewportDesc; }

	f32_t Random(f32_t fMin = 0.f, f32_t fMax = 1.f)
	{
		return fMin + (static_cast<f32_t>(rand()) / RAND_MAX) * (fMax - fMin);
	}

public:
	HRESULT Initialize_Engine(const ENGINE_DESC& EngineDesc, ComPtr<ID3D11Device>& pOutDevice, ComPtr<ID3D11DeviceContext>& pOutContext);
	void Update_Engine(f32_t fTimeDelta);
	HRESULT Render_Begin(const float4_t* pClearColor);
	HRESULT Render();
	HRESULT Render_End();
	HRESULT Clear_Resources(uint32_t iClearLevelID);

public: /* For.Graphic_Device */

public: /* For.Input_Device */
	int8_t Get_DIKeyState(uint8_t byKeyID);
	int8_t Get_DIMouseState(DIM eMouse);
	int32_t Get_DIMouseMove(DIMM eMouseState);
	void Set_CursorLock(bool_t isLocked);
	bool_t Is_CursorLocked() const;

public: /* For. Timer_Manager */
	f32_t Get_TimeDelta(const wstring_t& strTimerTag);
	HRESULT Add_Timer(const wstring_t& strTimerTag);
	void Update_TimeDelta(const wstring_t& strTimerTag);

public: /* For. Level_Manager */
	HRESULT Change_Level(uint32_t iCurrentLevelID, unique_ptr<class CLevel> pNewLevel);

public: /* For. Prototype_Manager */
	HRESULT Add_Prototype(uint32_t iLevelIndex, const wstring_t& strPrototypeTag, unique_ptr<class CPrototype> pPrototype);
	shared_ptr<CPrototype> Clone_Prototype(uint32_t iLevelIndex, const wstring_t& strPrototypeTag, void* pArg = nullptr);

public: /* For. Object_Mananger */
	shared_ptr<CComponent> Get_Component(uint32_t iLevelIndex, const wstring_t& strLayerTag, const wstring_t& strComponentTag, uint32_t iIndex);
	shared_ptr<CComponent> Get_Component(uint32_t iLevelIndex, const wstring_t& strLayerTag, const wstring_t& strPartTag, const wstring_t& strComponentTag, uint32_t iIndex);
	const list<shared_ptr<class CGameObject>>& Get_GameObjects_in_Layer(uint32_t iLevelIndex, const wstring_t& strLayerTag);
	HRESULT Add_GameObject_to_Layer(uint32_t iPrototypeLevelIndex, const wstring_t& strPrototypeTag, uint32_t iLayerLevelIndex, const wstring_t& strLayerTag, void* pArg = nullptr, shared_ptr<class CGameObject>* ppOut = nullptr);
	HRESULT Remove_GameObject_from_Layer(uint32_t iLayerLevelIndex, const wstring_t& strLayerTag, const shared_ptr<CGameObject>& pGameObject);

public: /* For. Renderer */
	HRESULT Add_RenderObject(RENDERGROUP eRenderGroupID, shared_ptr<class CGameObject> pRenderObject);
#ifdef _DEBUG
	HRESULT Add_DebugComponent(shared_ptr<class CComponent> pDebugComponent);
#endif

public: /* For. Collision_Manager */
	void   Add_Collider(shared_ptr<class CTransform> pTransformCom, f32_t fRadius, f32_t fHalfHeight);
	bool_t Check_Collision(const shared_ptr<class CTransform>& pSelfTransformCom, fvector_t vProposedPos, f32_t fSelfRadius, f32_t fSelfHalfHeight);

public: /* For. Hit_Manager */
	void   Add_HitBox(shared_ptr<class CCollider> pCollider, class CGameObject* pOwner, int32_t iTeam, f32_t fDamage, function<void(class CGameObject* pTarget)> OnLanded = nullptr);
	void   Add_HurtBox(shared_ptr<class CCollider> pCollider, class CGameObject* pOwner, int32_t iTeam, function<void(f32_t fDamage, class CGameObject* pAttacker, float3_t vHitPos)> OnHit);

public: /* For. PipeLine */
	void Set_Transform(D3DTS eType, fmatrix_t TransformMatrix);
	const float4_t* Get_CamPosition();
	const float4x4_t* Get_Transform(D3DTS eType);
	const float4x4_t* Get_InverseTransform(D3DTS eType);
	bool_t World_To_Screen(const float3_t& vWorldPos, float2_t& vOutScreenPos);
	bool_t isIn_Frustum_World(const float3_t& vWorldPos, f32_t fRadius);
	HRESULT Bind_CamPosition(shared_ptr<class CShader> pShader, const char_t* pConstantName);
	HRESULT Bind_Transform(shared_ptr<class CShader> pShader, const char_t* pConstantName, D3DTS eType);
	HRESULT Bind_InverseTransform(shared_ptr<class CShader> pShader, const char_t* pConstantName, D3DTS eType);

public: /* For. Light */
	LIGHT_DESC* Get_LightDesc(uint32_t iIndex);
	HRESULT Add_Light(const LIGHT_DESC& LightDesc);
	HRESULT Render_Lights(shared_ptr<class CShader> pShader, shared_ptr<class CVIBuffer_Rect> pVIBuffer);

public: /* For.Font_Manager */
	HRESULT Add_Font(const wstring& strFontTag, const tchar_t* pFontFilePath);
	void Draw_Text(const wstring& strFontTag, const tchar_t* pText, const float2_t& vPosition, fvector_t vColor = Colors::White, f32_t fRotation = 0.f, const float2_t& vOrigin = float2_t(0.f, 0.f), f32_t fScale = 1.f);

public: /* For.Sound_Manager */
	HRESULT Load_Sound(const wstring_t& strSoundTag, const wstring_t& strFilePath);
	void Play_Sound(const wstring_t& strSoundTag, f32_t fVolume = 1.f, bool_t isLoop = false);
	void Play_BGM(const wstring_t& strSoundTag, f32_t fVolume = 1.f);
	void Stop_Sound(const wstring_t& strSoundTag);
	void Stop_BGM();
	void Stop_All_Sounds();
	void Set_SoundVolume(const wstring_t& strSoundTag, f32_t fVolume);
	void Set_MasterVolume(f32_t fVolume);
	HRESULT Load_Sound_3D(const wstring_t& strSoundTag, const wstring_t& strFilePath);
	void Play_Sound_3D(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume = 1.f, f32_t fMinDistance = 2.f, f32_t fMaxDistance = 20.f);
	void Play_Sound_3D_OneShot(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume = 1.f, f32_t fMinDistance = 2.f, f32_t fMaxDistance = 20.f);
	uint32_t Play_Sound_3D_Looping(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume = 1.f, f32_t fMinDistance = 2.f, f32_t fMaxDistance = 20.f);
	void Update_Sound_3D(uint32_t iHandle, const float3_t& vWorldPos);
	void Stop_Sound_3D(uint32_t iHandle);
	void Stop_3D_Sounds();

public: /* For.Target_Manager */
	HRESULT Add_RenderTarget(const wstring_t& strTargetTag, uint32_t iWidth, uint32_t iHeight, DXGI_FORMAT ePixelFormat, const float4_t& vClearColor);
	HRESULT Add_MRT(const wstring_t& strMRTTag, const wstring_t& strTargetTag);
	HRESULT Begin_MRT(const wstring_t& strMRTTag);
	HRESULT End_MRT();
	HRESULT Bind_RT_SRV(const wstring_t& strTargetTag, shared_ptr<class CShader> pShader, const char_t* pConstantName);

#ifdef _DEBUG
public:
	HRESULT Ready_RT_DebugDesc(const wstring_t& strTargetTag, f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY);
	HRESULT Render_MRT(const wstring_t& strMRTTag, shared_ptr<class CShader> pShader, shared_ptr<class CVIBuffer_Rect> pVIBuffer);
#endif

private:
	unique_ptr<class CTimer_Manager> m_pTimer_Manager = { nullptr };
	unique_ptr<class CGraphic_Device> m_pGraphic_Device = { nullptr };
	unique_ptr<class CInput_Device> m_pInput_Device = { nullptr };
	unique_ptr<class CLevel_Manager> m_pLevel_Manager = { nullptr };
	unique_ptr<class CPrototype_Manager> m_pPrototype_Manager = { nullptr };
	unique_ptr<class CObject_Manager> m_pObject_Manager = { nullptr };
	unique_ptr<class CRenderer> m_pRenderer = { nullptr };
	unique_ptr<class CPipeLine> m_pPipeLine = { nullptr };
	unique_ptr<class CCollision_Manager> m_pCollision_Manager = { nullptr };
	unique_ptr<class CHit_Manager> m_pHit_Manager = { nullptr };
	unique_ptr<class CLight_Manager> m_pLight_Manager = { nullptr };
	unique_ptr<class CFont_Manager> m_pFont_Manager = { nullptr };
	unique_ptr<class CTarget_Manager> m_pTarget_Manager = { nullptr };
	unique_ptr<class CSound_Manager> m_pSound_Manager = { nullptr };

private:
	float2_t m_vViewportDesc = {};

public:
	void Release_Engine();
};

NS_END