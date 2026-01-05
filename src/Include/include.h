#pragma once


#include <vector>
#include <cmath>
#include <iostream>
#include "../SDK/output/offsets.hpp"
#include "../SDK/output/client_dll.hpp"
#include "../SDK/output/buttons.hpp"

#include <TlHelp32.h>
#include <vector>
#include <algorithm>

#include <thread>
#include <chrono>
#include <tchar.h>

#include <Windows.h>
#include <thread> 
#include <chrono>
#include <iostream>
#include <d3d11.h>
#include <cmath>
#include <vector>
#include <string>

#include <filesystem>
#include <fstream>
#include "../Memory/memy.h"

#include "../overlay.h"

#include <mutex>
#include <map>
#include <unordered_map>


#define M_PI 3.14159265358979323846

#pragma warning(disable: 4005)

#define DEBUG 1

typedef HRESULT(__stdcall* Present) (IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);
typedef LRESULT(CALLBACK* WNDPROC)(HWND, UINT, WPARAM, LPARAM);

template <typename T> T Read(uint64_t addr)
{
	T Novalue = {};
	if (!IsBadReadPtr((const void*)addr, sizeof(T)))
	{
		return *(T*)(addr);
	}
	else
	{
		return Novalue;
	}

};