#include <iostream>
#include <Windows.h>
#include "../src/overlay.h"
#include "../SDK/output/client_dll.hpp"
#include "../SDK/output/offsets.hpp"
#include "../SDK/output/buttons.hpp"
#include "../Settings.hpp"
#include <thread>

using namespace overlay;

void overlay::FovChanger() {
	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, procID);

	uintptr_t fovOffset = 0x13F902B19E0;

	if (!WriteProcessMemory(hProcess, (LPVOID)fovOffset, &Settings::FovChangerValue, sizeof(Settings::FovChangerValue), NULL)) {
		CloseHandle(hProcess);
	}
}

void bhop()
{
	if (GetAsyncKeyState(VK_SPACE))
	{
		static bool bhop = false;
		if (!bhop) {
			Sleep((int)(Settings::BunnyDelay * 1000));
			memory::Write<int>(ModuleBase + cs2_dumper::buttons::jump, 65537);
			bhop = true;
		}
		if (bhop) {
			Sleep((int)(Settings::BunnyDelay * 1000));
			memory::Write<int>(ModuleBase + cs2_dumper::buttons::jump, 256);
			bhop = false;
		}
	}
}
void overlay::BunnyHop() {

	std::thread bhopThread(bhop);

	bhopThread.detach();


}