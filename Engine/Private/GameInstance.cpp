#include "GameInstance.h"

#include "Graphic_Device.h"
#include "Input_Device.h"
#include "Timer_Manager.h"
#include "Level_Manager.h"
#include "Prototype_Manager.h"
#include "Object_Manager.h"
#include "Renderer.h"
#include "PipeLine.h"
#include "Collision_Manager.h"
#include "Hit_Manager.h"
#include "Light_Manager.h"
#include "Font_Manager.h"
#include "Target_Manager.h"
#include "Sound_Manager.h"

CGameInstance::CGameInstance()
{
}

CGameInstance::~CGameInstance()
{
}

HRESULT CGameInstance::Initialize_Engine(const ENGINE_DESC& EngineDesc, ComPtr<ID3D11Device>& pOutDevice, ComPtr<ID3D11DeviceContext>& pOutContext)
{
	m_vViewportDesc = float2_t(EngineDesc.iWinSizeX, EngineDesc.iWinSizeY);

	m_pGraphic_Device = CGraphic_Device::Create(EngineDesc.hWnd, EngineDesc.eWinMode, EngineDesc.iWinSizeX, EngineDesc.iWinSizeY, pOutDevice, pOutContext);
	if (!m_pGraphic_Device)
		return E_FAIL;

	m_pInput_Device = CInput_Device::Create(EngineDesc.hInst, EngineDesc.hWnd);
	if (!m_pInput_Device)
		return E_FAIL;

	m_pTarget_Manager = CTarget_Manager::Create(pOutDevice, pOutContext);
	if (!m_pTarget_Manager)
		return E_FAIL;

	m_pRenderer = CRenderer::Create(pOutDevice, pOutContext);
	if (!m_pRenderer)
		return E_FAIL;

	m_pTimer_Manager = CTimer_Manager::Create();
	if (!m_pTimer_Manager)
		return E_FAIL;

	m_pPrototype_Manager = CPrototype_Manager::Create(EngineDesc.iNumLevels);
	if (!m_pPrototype_Manager)
		return E_FAIL;

	m_pObject_Manager = CObject_Manager::Create(EngineDesc.iNumLevels);
	if (!m_pObject_Manager)
		return E_FAIL;

	m_pLevel_Manager = CLevel_Manager::Create();
	if (!m_pLevel_Manager)
		return E_FAIL;

	m_pPipeLine = CPipeLine::Create();
	if (!m_pPipeLine)
		return E_FAIL;

	m_pCollision_Manager = CCollision_Manager::Create();
	if (!m_pCollision_Manager)
		return E_FAIL;

	m_pHit_Manager = CHit_Manager::Create();
	if (!m_pHit_Manager)
		return E_FAIL;

	m_pLight_Manager = CLight_Manager::Create();
	if (!m_pLight_Manager)
		return E_FAIL;
	
	m_pFont_Manager = CFont_Manager::Create(pOutDevice, pOutContext);
	if (!m_pFont_Manager)
		return E_FAIL;

	m_pSound_Manager = CSound_Manager::Create();
	if (!m_pSound_Manager)
		return E_FAIL;

	return S_OK;
}

void CGameInstance::Update_Engine(f32_t fTimeDelta)
{
	m_pInput_Device->Update();

	m_pObject_Manager->Priority_Update(fTimeDelta);

	m_pPipeLine->Update();

	m_pObject_Manager->Update(fTimeDelta);
	m_pHit_Manager->Check_Hits();
	m_pHit_Manager->Clear();
	m_pCollision_Manager->Clear();
	m_pObject_Manager->Late_Update(fTimeDelta);

	m_pLevel_Manager->Update(fTimeDelta);

	/* 3D 리스너를 카메라 기준으로 갱신 (인버스 뷰행렬 3행=forward, 2행=up) */
	const float4_t* pCamPos = m_pPipeLine->Get_CamPosition();
	const float4x4_t* pCamWorld = m_pPipeLine->Get_InverseTransform(D3DTS::VIEW);
	m_pSound_Manager->Update_Listener(
		float3_t(pCamPos->x, pCamPos->y, pCamPos->z),
		float3_t(pCamWorld->_31, pCamWorld->_32, pCamWorld->_33),
		float3_t(pCamWorld->_21, pCamWorld->_22, pCamWorld->_23));

	m_pSound_Manager->Update();
}

HRESULT CGameInstance::Render_Begin(const float4_t* pClearColor)
{
	if (FAILED(m_pGraphic_Device->Clear_BackBuffer_View(pClearColor)))
		return E_FAIL;

	if (FAILED(m_pGraphic_Device->Clear_DepthStencil_View()))
		return E_FAIL;

	return S_OK;
}

HRESULT CGameInstance::Render()
{
	if (FAILED(m_pRenderer->Draw()))
		return E_FAIL;

	if (FAILED(m_pLevel_Manager->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CGameInstance::Render_End()
{
	return m_pGraphic_Device->Present();
}

HRESULT CGameInstance::Clear_Resources(uint32_t iClearLevelID)
{
	if (FAILED(m_pObject_Manager->Clear(iClearLevelID)))
		return E_FAIL;

	if (FAILED(m_pPrototype_Manager->Clear(iClearLevelID)))
		return E_FAIL;

	return S_OK;
}

int8_t CGameInstance::Get_DIKeyState(uint8_t byKeyID)
{
	return m_pInput_Device->Get_DIKeyState(byKeyID);
}

int8_t CGameInstance::Get_DIMouseState(DIM eMouse)
{
	return m_pInput_Device->Get_DIMouseState(eMouse);
}

int32_t CGameInstance::Get_DIMouseMove(DIMM eMouseState)
{
	return m_pInput_Device->Get_DIMouseMove(eMouseState);
}

void CGameInstance::Set_CursorLock(bool_t isLocked)
{
	m_pInput_Device->Set_CursorLock(isLocked);
}

bool_t CGameInstance::Is_CursorLocked() const
{
	return m_pInput_Device->Is_CursorLocked();
}

f32_t CGameInstance::Get_TimeDelta(const wstring_t& strTimerTag)
{
	return m_pTimer_Manager->Get_TimeDelta(strTimerTag);
}

HRESULT CGameInstance::Add_Timer(const wstring_t& strTimerTag)
{
	return m_pTimer_Manager->Add_Timer(strTimerTag);
}

void CGameInstance::Update_TimeDelta(const wstring_t& strTimerTag)
{
	m_pTimer_Manager->Update_TimeDelta(strTimerTag);
}

HRESULT CGameInstance::Change_Level(uint32_t iCurrentLevelID, unique_ptr<class CLevel> pNewLevel)
{
	return m_pLevel_Manager->Change_Level(iCurrentLevelID, move(pNewLevel));
}

HRESULT CGameInstance::Add_Prototype(uint32_t iLevelIndex, const wstring_t& strPrototypeTag, unique_ptr<class CPrototype> pPrototype)
{
	return m_pPrototype_Manager->Add_Prototype(iLevelIndex, strPrototypeTag, move(pPrototype));
}

shared_ptr<CPrototype> CGameInstance::Clone_Prototype(uint32_t iLevelIndex, const wstring_t& strPrototypeTag, void* pArg)
{
	return m_pPrototype_Manager->Clone_Prototype(iLevelIndex, strPrototypeTag, pArg);
}

shared_ptr<CComponent> CGameInstance::Get_Component(uint32_t iLevelIndex, const wstring_t& strLayerTag, const wstring_t& strComponentTag, uint32_t iIndex)
{
	return m_pObject_Manager->Get_Component(iLevelIndex, strLayerTag, strComponentTag, iIndex);
}

shared_ptr<CComponent> CGameInstance::Get_Component(uint32_t iLevelIndex, const wstring_t& strLayerTag, const wstring_t& strPartTag, const wstring_t& strComponentTag, uint32_t iIndex)
{
	return m_pObject_Manager->Get_Component(iLevelIndex, strLayerTag, strPartTag, strComponentTag, iIndex);
}

const list<shared_ptr<CGameObject>>& CGameInstance::Get_GameObjects_in_Layer(uint32_t iLevelIndex, const wstring_t& strLayerTag)
{
	return m_pObject_Manager->Get_GameObjects_in_Layer(iLevelIndex, strLayerTag);
}

HRESULT CGameInstance::Add_GameObject_to_Layer(uint32_t iPrototypeLevelIndex, const wstring_t& strPrototypeTag, uint32_t iLayerLevelIndex, const wstring_t& strLayerTag, void* pArg, shared_ptr<CGameObject>* ppOut)
{
	return m_pObject_Manager->Add_GameObject_to_Layer(iPrototypeLevelIndex, strPrototypeTag, iLayerLevelIndex, strLayerTag, pArg, ppOut);
}

HRESULT CGameInstance::Remove_GameObject_from_Layer(uint32_t iLayerLevelIndex, const wstring_t& strLayerTag, const shared_ptr<CGameObject>& pGameObject)
{
	return m_pObject_Manager->Remove_GameObject_from_Layer(iLayerLevelIndex, strLayerTag, pGameObject);
}

HRESULT CGameInstance::Add_RenderObject(RENDERGROUP eRenderGroupID, shared_ptr<class CGameObject> pRenderObject)
{
	return m_pRenderer->Add_RenderObject(eRenderGroupID, pRenderObject);
}

#ifdef _DEBUG
HRESULT CGameInstance::Add_DebugComponent(shared_ptr<class CComponent> pDebugComponent)
{
	return m_pRenderer->Add_DebugComponent(pDebugComponent);
}
#endif

void CGameInstance::Add_Collider(shared_ptr<CTransform> pTransformCom, f32_t fRadius, f32_t fHalfHeight)
{
	m_pCollision_Manager->Add_Collider(pTransformCom, fRadius, fHalfHeight);
}

bool_t CGameInstance::Check_Collision(const shared_ptr<CTransform>& pSelfTransformCom, fvector_t vProposedPos, f32_t fSelfRadius, f32_t fSelfHalfHeight)
{
	return m_pCollision_Manager->Check_Collision(pSelfTransformCom, vProposedPos, fSelfRadius, fSelfHalfHeight);
}

void CGameInstance::Add_HitBox(shared_ptr<CCollider> pCollider, CGameObject* pOwner, int32_t iTeam, f32_t fDamage, function<void(CGameObject*)> OnLanded)
{
	m_pHit_Manager->Add_HitBox(pCollider, pOwner, iTeam, fDamage, OnLanded);
}

void CGameInstance::Add_HurtBox(shared_ptr<CCollider> pCollider, CGameObject* pOwner, int32_t iTeam, function<void(f32_t, CGameObject*, float3_t)> OnHit)
{
	m_pHit_Manager->Add_HurtBox(pCollider, pOwner, iTeam, OnHit);
}

void CGameInstance::Set_Transform(D3DTS eType, fmatrix_t TransformMatrix)
{
	m_pPipeLine->Set_Transform(eType, TransformMatrix);
}

const float4_t* CGameInstance::Get_CamPosition()
{
	return m_pPipeLine->Get_CamPosition();
}

const float4x4_t* CGameInstance::Get_Transform(D3DTS eType)
{
	return m_pPipeLine->Get_Transform(eType);
}

const float4x4_t* CGameInstance::Get_InverseTransform(D3DTS eType)
{
	return m_pPipeLine->Get_InverseTransform(eType);
}

bool_t CGameInstance::World_To_Screen(const float3_t& vWorldPos, float2_t& vOutScreenPos)
{
	return m_pPipeLine->World_To_Screen(vWorldPos, m_vViewportDesc, vOutScreenPos);
}

bool_t CGameInstance::isIn_Frustum_World(const float3_t& vWorldPos, f32_t fRadius)
{
	return m_pPipeLine->isIn_Frustum_World(vWorldPos, fRadius);
}

HRESULT CGameInstance::Bind_CamPosition(shared_ptr<class CShader> pShader, const char_t* pConstantName)
{
	return m_pPipeLine->Bind_CamPosition(pShader, pConstantName);
}

HRESULT CGameInstance::Bind_Transform(shared_ptr<class CShader> pShader, const char_t* pConstantName, D3DTS eType)
{
	return m_pPipeLine->Bind_Transform(pShader, pConstantName, eType);
}

HRESULT CGameInstance::Bind_InverseTransform(shared_ptr<class CShader> pShader, const char_t* pConstantName, D3DTS eType)
{
	return m_pPipeLine->Bind_InverseTransform(pShader, pConstantName, eType);
}

LIGHT_DESC* CGameInstance::Get_LightDesc(uint32_t iIndex)
{
	return m_pLight_Manager->Get_LightDesc(iIndex);
}

HRESULT CGameInstance::Add_Light(const LIGHT_DESC& LightDesc)
{
	return m_pLight_Manager->Add_Light(LightDesc);
}

HRESULT CGameInstance::Render_Lights(shared_ptr<class CShader> pShader, shared_ptr<class CVIBuffer_Rect> pVIBuffer)
{
	return m_pLight_Manager->Render_Lights(pShader, pVIBuffer);
}

HRESULT CGameInstance::Add_Font(const wstring& strFontTag, const tchar_t* pFontFilePath)
{
	return m_pFont_Manager->Add_Font(strFontTag, pFontFilePath);
}

void CGameInstance::Draw_Text(const wstring& strFontTag, const tchar_t* pText, const float2_t& vPosition, fvector_t vColor, f32_t fRotation, const float2_t& vOrigin, f32_t fScale)
{
	return m_pFont_Manager->Draw(strFontTag, pText, vPosition, vColor, fRotation, vOrigin, fScale);
}

HRESULT CGameInstance::Load_Sound(const wstring_t& strSoundTag, const wstring_t& strFilePath)
{
	return m_pSound_Manager->Load_Sound(strSoundTag, strFilePath);
}

void CGameInstance::Play_Sound(const wstring_t& strSoundTag, f32_t fVolume, bool_t isLoop)
{
	m_pSound_Manager->Play_Sound(strSoundTag, fVolume, isLoop);
}

void CGameInstance::Play_BGM(const wstring_t& strSoundTag, f32_t fVolume)
{
	m_pSound_Manager->Play_BGM(strSoundTag, fVolume);
}

void CGameInstance::Stop_Sound(const wstring_t& strSoundTag)
{
	m_pSound_Manager->Stop_Sound(strSoundTag);
}

void CGameInstance::Stop_BGM()
{
	m_pSound_Manager->Stop_BGM();
}

void CGameInstance::Stop_All_Sounds()
{
	m_pSound_Manager->Stop_All_Sounds();
}

void CGameInstance::Set_SoundVolume(const wstring_t& strSoundTag, f32_t fVolume)
{
	m_pSound_Manager->Set_SoundVolume(strSoundTag, fVolume);
}

void CGameInstance::Set_MasterVolume(f32_t fVolume)
{
	m_pSound_Manager->Set_MasterVolume(fVolume);
}

HRESULT CGameInstance::Load_Sound_3D(const wstring_t& strSoundTag, const wstring_t& strFilePath)
{
	return m_pSound_Manager->Load_Sound_3D(strSoundTag, strFilePath);
}

void CGameInstance::Play_Sound_3D(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume, f32_t fMinDistance, f32_t fMaxDistance)
{
	m_pSound_Manager->Play_Sound_3D(strSoundTag, vWorldPos, fVolume, fMinDistance, fMaxDistance);
}

void CGameInstance::Play_Sound_3D_OneShot(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume, f32_t fMinDistance, f32_t fMaxDistance)
{
	m_pSound_Manager->Play_Sound_3D_OneShot(strSoundTag, vWorldPos, fVolume, fMinDistance, fMaxDistance);
}

uint32_t CGameInstance::Play_Sound_3D_Looping(const wstring_t& strSoundTag, const float3_t& vWorldPos, f32_t fVolume, f32_t fMinDistance, f32_t fMaxDistance)
{
	return m_pSound_Manager->Play_Sound_3D_Looping(strSoundTag, vWorldPos, fVolume, fMinDistance, fMaxDistance);
}

void CGameInstance::Update_Sound_3D(uint32_t iHandle, const float3_t& vWorldPos)
{
	m_pSound_Manager->Update_Sound_3D(iHandle, vWorldPos);
}

void CGameInstance::Stop_Sound_3D(uint32_t iHandle)
{
	m_pSound_Manager->Stop_Sound_3D(iHandle);
}

void CGameInstance::Stop_3D_Sounds()
{
	m_pSound_Manager->Stop_3D_Sounds();
}

HRESULT CGameInstance::Add_RenderTarget(const wstring_t& strTargetTag, uint32_t iWidth, uint32_t iHeight, DXGI_FORMAT ePixelFormat, const float4_t& vClearColor)
{
	return m_pTarget_Manager->Add_RenderTarget(strTargetTag, iWidth, iHeight, ePixelFormat, vClearColor);
}

HRESULT CGameInstance::Add_MRT(const wstring_t& strMRTTag, const wstring_t& strTargetTag)
{
	return m_pTarget_Manager->Add_MRT(strMRTTag, strTargetTag);
}

HRESULT CGameInstance::Begin_MRT(const wstring_t& strMRTTag)
{
	return m_pTarget_Manager->Begin_MRT(strMRTTag);
}

HRESULT CGameInstance::End_MRT()
{
	return m_pTarget_Manager->End_MRT();
}

HRESULT CGameInstance::Bind_RT_SRV(const wstring_t& strTargetTag, shared_ptr<class CShader> pShader, const char_t* pConstantName)
{
	return m_pTarget_Manager->Bind_SRV(strTargetTag, pShader, pConstantName);
}

#ifdef _DEBUG

HRESULT CGameInstance::Ready_RT_DebugDesc(const wstring_t& strTargetTag, f32_t fX, f32_t fY, f32_t fSizeX, f32_t fSizeY)
{
	return m_pTarget_Manager->Ready_DebugDesc(strTargetTag, fX, fY, fSizeX, fSizeY);
}

HRESULT CGameInstance::Render_MRT(const wstring_t& strMRTTag, shared_ptr<class CShader> pShader, shared_ptr<class CVIBuffer_Rect> pVIBuffer)
{
	return m_pTarget_Manager->Render_MRT(strMRTTag, pShader, pVIBuffer);
}

#endif

void CGameInstance::Release_Engine()
{
	m_pSound_Manager.reset();
	m_pTarget_Manager.reset();
	m_pFont_Manager.reset();
	m_pLight_Manager.reset();
	m_pHit_Manager.reset();
	m_pCollision_Manager.reset();
	m_pPipeLine.reset();
	m_pRenderer.reset();
	m_pObject_Manager.reset();
	m_pPrototype_Manager.reset();
	m_pLevel_Manager.reset();
	m_pTimer_Manager.reset();
	m_pInput_Device.reset();
	m_pGraphic_Device.reset();
}
