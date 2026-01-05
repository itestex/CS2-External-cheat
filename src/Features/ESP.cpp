#include <iostream>
#include <Windows.h>
#include "../SDK/output/client_dll.hpp"
#include "../SDK/output/offsets.hpp"
#include "../overlay.h"
#include "../Settings.hpp"
#include "memory.h"
#include <thread>
#include "imgui.h"
#include "../Include/T3XDvec.h"
#include "../Include/w2s.h"


static uintptr_t GetEntityByIndex(uintptr_t entityList, int index)
{
    if (!entityList) return 0;

    uintptr_t listEntry = memory::Read<uintptr_t>(
        entityList + (8 * ((index & 0x7FFF) >> 9)) + 16
    );
    if (!listEntry) return 0;

    return memory::Read<uintptr_t>(
        listEntry + 112 * (index & 0x1FF)
    );
}

static uintptr_t GetEntityFromHandle(uintptr_t entityList, uint32_t handle)
{
    if (!entityList || !handle) return 0;

    uintptr_t listEntry = memory::Read<uintptr_t>(
        entityList + (8 * ((handle & 0x7FFF) >> 9)) + 16
    );
    if (!listEntry) return 0;

    return memory::Read<uintptr_t>(
        listEntry + 112 * (handle & 0x1FF)
    );
}

void overlay::ESP()
{
    uintptr_t EntityList = memory::Read<uintptr_t>(
        ModuleBase + cs2_dumper::offsets::client_dll::dwEntityList
    );

    uintptr_t LocalPlayerController = memory::Read<uintptr_t>(
        ModuleBase + cs2_dumper::offsets::client_dll::dwLocalPlayerController
    );

    if (!EntityList || !LocalPlayerController)
        return;

    int LocalPlayerTeam = memory::Read<int>(
        LocalPlayerController + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum
    );

    uint32_t LocalPawnHandle = memory::Read<uint32_t>(
        LocalPlayerController + cs2_dumper::schemas::client_dll::CCSPlayerController::m_hPlayerPawn
    );

    uintptr_t LocalPlayerPawn = GetEntityFromHandle(EntityList, LocalPawnHandle);
    if (!LocalPlayerPawn)
        return;

    view_matrix_t ViewMatrix = memory::Read<view_matrix_t>(
        ModuleBase + cs2_dumper::offsets::client_dll::dwViewMatrix
    );

    ImVec2 screenSize = ImGui::GetIO().DisplaySize;
    ImDrawList* drawList = ImGui::GetBackgroundDrawList();

    for (int i = 1; i <= 64; i++)
    {
        uintptr_t PlayerController = GetEntityByIndex(EntityList, i);
        if (!PlayerController)
            continue;

        int PlayerTeam = memory::Read<int>(
            PlayerController + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iTeamNum
        );

        if (Settings::Team && PlayerTeam == LocalPlayerTeam)
            continue;

        uint32_t PlayerPawnHandle = memory::Read<uint32_t>(
            PlayerController + cs2_dumper::schemas::client_dll::CCSPlayerController::m_hPlayerPawn
        );

        uintptr_t PlayerPawn = GetEntityFromHandle(EntityList, PlayerPawnHandle);
        if (!PlayerPawn || PlayerPawn == LocalPlayerPawn)
            continue;

        int PlayerHealth = memory::Read<int>(
            PlayerPawn + cs2_dumper::schemas::client_dll::C_BaseEntity::m_iHealth
        );

        if (PlayerHealth <= 0 || PlayerHealth > 100)
            continue;

        Vec3 PlayerOrigin = memory::Read<Vec3>(
            PlayerPawn + cs2_dumper::schemas::client_dll::C_BasePlayerPawn::m_vOldOrigin
        );

        Vec2 screenOrigin, screenHead;

        if (!w2s(screenSize, PlayerOrigin, screenOrigin, ViewMatrix))
            continue;

        if (!w2s(screenSize, PlayerOrigin + Vec3{ 0.f, 0.f, 72.f }, screenHead, ViewMatrix))
            continue;

        float height = screenOrigin.y - screenHead.y;
        float width = height * 0.6f;

        ImVec2 topLeft(screenHead.x - width / 2.f, screenHead.y);
        ImVec2 bottomRight(screenHead.x + width / 2.f, screenOrigin.y);

        ImVec2 namePosition(topLeft.x, topLeft.y - 15.f), healthPosition(topLeft.x, bottomRight.y + 5.f);

        char healthTXT[12];
        sprintf_s(healthTXT, "%d HP", PlayerHealth);
        if (Settings::Name) {
            char nameBuffer[128] = { 0 };

            uintptr_t namePtr = memory::Read<uintptr_t>(PlayerController + cs2_dumper::schemas::client_dll::CCSPlayerController::m_sSanitizedPlayerName);
            if (namePtr && memory::Read(namePtr, nameBuffer, sizeof(nameBuffer))) {

                drawList->AddText(ImVec2(screenHead.x - ImGui::CalcTextSize(nameBuffer).x / 2.f, screenHead.y - 15.f), IM_COL32(255, 255, 255, 255), nameBuffer);
            }
        }
        if (Settings::Box) {
            drawList->AddRect(topLeft, bottomRight, IM_COL32(255, 255, 255, 255));
        }
        if (Settings::Fill) {
            drawList->AddRectFilled(topLeft, bottomRight, IM_COL32(1, 1, 1, 111));
        }
        if (Settings::Health) {
            drawList->AddText(healthPosition, IM_COL32(255, 255, 255, 255), healthTXT);
        }
    }
}