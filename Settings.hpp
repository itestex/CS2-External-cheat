#include <windows.h>
#include <iostream>

namespace Settings {
	inline bool Aimbot = false;
	inline bool TeamcheckAim = false;
	inline bool VisiblecheckAim = false;
	inline float AimFov = 333.0f;
	inline float Smooth = 333.0f;

	inline bool Enable = true;
	inline bool Team = true;
	inline bool Box = true;
	inline bool Fill = true;
	inline bool Name = true;
	inline bool Health = true;

	inline bool Triggerbot = false;
	inline bool TriggerbotTeamCheck = false;
	inline float DelayTriggerFirst = 0.001f;
	inline float DelayTriggerBetweenShots = 0.001f;
	
	inline bool FovChanger = false;
	inline float FovChangerValue = 90;

	inline bool BunnyHop = false;
	inline float BunnyDelay = 0.001f;
}