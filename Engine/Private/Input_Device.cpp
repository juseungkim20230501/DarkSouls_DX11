#include "Input_Device.h"

CInput_Device::CInput_Device()
{
	ZeroMemory(m_byKeyState, sizeof(m_byKeyState));
}

CInput_Device::~CInput_Device()
{
}

HRESULT CInput_Device::Initialize(HINSTANCE hInst, HWND hWnd)
{
	m_hWnd = hWnd;

	if (FAILED(DirectInput8Create(hInst,
		DIRECTINPUT_VERSION,
		IID_IDirectInput8,
		(void**)&m_pInputSDK,
		NULL)))
		return E_FAIL;

	if (FAILED(m_pInputSDK->CreateDevice(GUID_SysKeyboard, &m_pKeyBoard, nullptr)))
		return E_FAIL;

	m_pKeyBoard->SetDataFormat(&c_dfDIKeyboard);

	m_pKeyBoard->SetCooperativeLevel(hWnd, DISCL_BACKGROUND | DISCL_NONEXCLUSIVE);

	m_pKeyBoard->Acquire();


	if (FAILED(m_pInputSDK->CreateDevice(GUID_SysMouse, &m_pMouse, nullptr)))
		return E_FAIL;


	m_pMouse->SetDataFormat(&c_dfDIMouse);

	m_pMouse->SetCooperativeLevel(hWnd, DISCL_BACKGROUND | DISCL_NONEXCLUSIVE);

	m_pMouse->Acquire();


	return S_OK;
}

void CInput_Device::Update()
{
	m_pKeyBoard->GetDeviceState(256, m_byKeyState);
	m_pMouse->GetDeviceState(sizeof(m_tMouseState), &m_tMouseState);
}

void CInput_Device::Set_CursorLock(bool_t isLocked)
{
	m_isCursorLocked = isLocked;

	ShowCursor(!isLocked);

	if (false == isLocked)
	{
		ClipCursor(nullptr);
		return;
	}

	RECT rcClient;
	GetClientRect(m_hWnd, &rcClient);

	::POINT ptCenter = { (rcClient.right - rcClient.left) / 2, (rcClient.bottom - rcClient.top) / 2 };
	ClientToScreen(m_hWnd, &ptCenter);

	RECT rcClip = { ptCenter.x, ptCenter.y, ptCenter.x, ptCenter.y };
	ClipCursor(&rcClip);
}

unique_ptr<CInput_Device> CInput_Device::Create(HINSTANCE hInst, HWND hWnd)
{
	auto pInstance = unique_ptr<CInput_Device>(new CInput_Device());

	if (FAILED(pInstance->Initialize(hInst, hWnd)))
	{
		MSG_BOX("Failed to Created: CInput_Device");
		return nullptr;
	}

	return pInstance;
}