#pragma once

#include <Windows.h>
#include <stdint.h>
#include <process.h>

#include "Client_Enum.h"

extern HWND g_hWnd;

namespace Client
{
	static const uint32_t g_iWinsizeX = { 1280 };
	static const uint32_t g_iWinsizeY = { 720 };
}

using namespace std;
using namespace Client;