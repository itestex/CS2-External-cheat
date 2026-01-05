#include "../src/overlay.h"
#include <iostream>

int main()
{
	overlay::procID = memory::GetProcID(L"cs2.exe");
	overlay::ModuleBase = memory::GetModuleBaseAddress(overlay::procID, L"client.dll");

	overlay::render();

	return 0;
}