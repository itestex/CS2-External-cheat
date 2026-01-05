#include <iostream>
#include <Windows.h>
#include "../SDK/output/client_dll.hpp"
#include "../SDK/output/offsets.hpp"
#include "../SDK/output/buttons.hpp"
#include "../Settings.hpp"
#include "memory.h"
#include "../Include/T3XDvec.h"
#include "../overlay.h"
#include <thread>
#include "../Include/T3XDw2s.h"

using namespace overlay;

void T3XD_Mouse(Vec2 position) {
    mouse_event(MOUSEEVENTF_MOVE, static_cast<DWORD>(position.x), static_cast<DWORD>(position.y), 0, 0);
}

void AimbotThread()
{
    struct Schema {
        uintptr_t address;

        Schema(uintptr_t addr) : address(addr) {}

        uint16_t GetTeam() const {
            return memory::Read<uint16_t>(address + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
        }

        uint16_t GetHealth() const {
            return memory::Read<uint16_t>(address + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);
        }

        uintptr_t GetBoneArrayPtr() const {
            const uintptr_t gameScene = memory::Read<uintptr_t>(
                address + cs2_dumper::schemas::client_dll::C_BaseEntity::m_pGameSceneNode
            );
            return memory::Read<uintptr_t>(
                gameScene + cs2_dumper::schemas::client_dll::CSkeletonInstance::m_modelState + 0x80
            );
        }

        Vec3 GetBonePosition(int boneId) const {
            return memory::Read<Vec3>(GetBoneArrayPtr() + boneId * 32);
        }

        uintptr_t Address() const {
            return address;
        }
    };

    Vec2 screenCenter = screenSize;
    screenCenter.x /= 2.f;
    screenCenter.y /= 2.f;

    Sleep(1);

    const uintptr_t localPlayerAddr =
        memory::Read<uintptr_t>(ModuleBase + cs2_dumper::offsets::client_dll::dwLocalPlayerPawn);
    if (!localPlayerAddr) return;

    Schema localPlayer(localPlayerAddr);
    const uint16_t localPlayerTeam = localPlayer.GetTeam();

    const uintptr_t entListAddr =
        memory::Read<uintptr_t>(ModuleBase + cs2_dumper::offsets::client_dll::dwEntityList);
    if (!entListAddr) return;

    ViewMatrix_ viewMatrix =
        memory::Read<ViewMatrix_>(ModuleBase + cs2_dumper::offsets::client_dll::dwViewMatrix);

    float closestDistance = FLT_MAX;
    Vec2 closestPoint{};

    for (int i = 1; i <= 64; i++)
    {
		//vou deixar comentarios para saberem oq foi alterado desde a versao anterior
        // acho que n vai precisar de uma aula só pra esse fix, se tiverem duvidas chamem no ticket!
    
        // ---------- FIX 1: precedência correta ----------
        const uintptr_t listEntry = memory::Read<uintptr_t>(entListAddr + 8 * ((i & 0x7FFF) >> 9) + 16);
        if (!listEntry) continue;

        // ---------- FIX 2: tamanho correto (112 agr) ----------
        const uintptr_t controllerAddr = memory::Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
        if (!controllerAddr) continue;

        // ---------- FIX 3: HANDLE como uint32 ----------
        const uint32_t playerPawnHandle = memory::Read<uint32_t>(controllerAddr + cs2_dumper::schemas::client_dll::CCSPlayerController::m_hPlayerPawn);
        if (!playerPawnHandle) continue;

        // ---------- FIX 4: resolver HANDLE corretamente ----------
        const uintptr_t pawnListEntry = memory::Read<uintptr_t>(entListAddr + 8 * ((playerPawnHandle & 0x7FFF) >> 9) + 16);
        if (!pawnListEntry) continue;

        const uintptr_t playerPawn = memory::Read<uintptr_t>(pawnListEntry + 112 * (playerPawnHandle & 0x1FF));
        if (!playerPawn || playerPawn == localPlayer.Address()) continue;

        Schema enemy(playerPawn);

        if (Settings::TeamcheckAim && enemy.GetTeam() == localPlayerTeam)
            continue;

        if (enemy.GetHealth() <= 0)
            continue;

        const Vec3 bonePos3D = enemy.GetBonePosition(6);
        Vec2 boneScreenPos;

        if (!WorldToScreen(viewMatrix.Matrix, bonePos3D, boneScreenPos))
            continue;

        float dist = boneScreenPos.distance_to(screenCenter);
        if (dist < closestDistance)
        {
            closestDistance = dist;
            closestPoint = boneScreenPos;
        }
    }

    if (closestDistance > Settings::AimFov)
        return;

    closestPoint.x -= screenCenter.x;
    closestPoint.y -= screenCenter.y;

    closestPoint.x *= Settings::Smooth;
    closestPoint.y *= Settings::Smooth;

    T3XD_Mouse(closestPoint);
}



void overlay::Aimbot() {
    std::thread aimbotThread(AimbotThread);

    aimbotThread.detach();
}

void TriggerbotThread() {
	static uintptr_t localplayer = memory::Read<uintptr_t>(ModuleBase + cs2_dumper::offsets::client_dll::dwLocalPlayerPawn);
	BYTE localplayer_team = memory::Read<BYTE>(localplayer + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);
	static uintptr_t entitylist = memory::Read<uintptr_t>(ModuleBase + cs2_dumper::offsets::client_dll::dwEntityList);

	int CrosshairEntityIndex = memory::Read<int>(localplayer + cs2_dumper::schemas::client_dll::C_CSPlayerPawn::m_iIDEntIndex);

	if (CrosshairEntityIndex < 0)
		return;

	uintptr_t listEntry = memory::Read<uintptr_t>(entitylist + 0x8 * (CrosshairEntityIndex >> 9) + 0x10);
	uintptr_t entity = memory::Read<uintptr_t>(listEntry + 120 * (CrosshairEntityIndex & 0x1ff));

	if (!entity)
		return;

	BYTE entity_Team = memory::Read<BYTE>(entity + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum);

    if (Settings::TriggerbotTeamCheck) {
        if (localplayer_team == entity_Team)
            return;
    }

	int entityHealth = memory::Read<int>(entity + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth);

	if (entityHealth <= 0)
		return;

	if (GetAsyncKeyState(VK_MENU)) {
		Sleep((int) (Settings::DelayTriggerBetweenShots * 1000));
		memory::Write<int>(ModuleBase + cs2_dumper::buttons::attack, 65537);
		Sleep((int) (Settings::DelayTriggerFirst * 1000));
		memory::Write<int>(ModuleBase + cs2_dumper::buttons::attack, 256);
	}
}

void overlay::Triggerbot() {

    std::thread triggerbotThread(TriggerbotThread);

    triggerbotThread.detach();


}