#pragma once

#include <Windows.h>
#include <stdint.h>
#include <process.h>

#include "Client_Enum.h"

extern HINSTANCE g_hInst;
extern HWND g_hWnd;

namespace Client
{
	static const uint32_t g_iWinSizeX = { 1280 };
	static const uint32_t g_iWinSizeY = { 720 };
}

using namespace std;
using namespace Client;