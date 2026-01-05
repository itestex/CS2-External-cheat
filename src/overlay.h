#pragma once
#define d_toggle_bind 0x24 /* VK_HOME */
#include "Memory/memy.h"

namespace overlay
{
	inline uintptr_t ModuleBase;
	inline uintptr_t procID;


	void draw_gui();
	void render();

	void Aimbot();

	void ESP();

	void Triggerbot();

	void BunnyHop();

	void FovChanger();

	void SkinChanger();

	inline bool enabled = true;
}
