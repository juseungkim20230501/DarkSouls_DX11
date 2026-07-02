#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CInput_Device final
{
private:
	CInput_Device();

public:
	~CInput_Device();

public:
	int8_t Get_DIKeyState(uint8_t byKeyID)
	{
		return m_byKeyState[byKeyID];
	}

	int8_t Get_DIMouseState(DIM eMouse)
	{
		return m_tMouseState.rgbButtons[ETOUI(eMouse)];
	}

	int32_t Get_DIMouseMove(DIMM eMouseState)
	{
		return *((reinterpret_cast<int32_t*>(&m_tMouseState)) + ETOUI(eMouseState));
	}

public:
	HRESULT Initialize(HINSTANCE hInst, HWND hWnd);
	void Update();
	void Set_CursorLock(bool_t isLocked);

private:
	ComPtr<IDirectInput8>			m_pInputSDK = { nullptr };

private:
	ComPtr<IDirectInputDevice8>		m_pKeyBoard = { nullptr };
	ComPtr<IDirectInputDevice8>		m_pMouse = { nullptr };

private:
	HWND					m_hWnd = { nullptr };
	int8_t					m_byKeyState[256] = {};
	DIMOUSESTATE			m_tMouseState = {};

public:
	static unique_ptr<CInput_Device> Create(HINSTANCE hInst, HWND hWnd);
};

NS_END