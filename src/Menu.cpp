#include "overlay.h"
#include <imgui.h>
#include "../Settings.hpp"

using namespace ImGui;

void overlay::draw_gui()
{
	static int currentTab = 0;

	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowRounding = 20.0f;
	style.FrameRounding = 5.0f;
	style.ChildRounding = 10.0f;

	//ImGui::SetNextWindowSize(ImVec2(600, 400));


	if (currentTab == 0) ImGui::SetNextWindowSize(ImVec2(450, 200), ImGuiCond_Always);
	if (currentTab == 1) ImGui::SetNextWindowSize(ImVec2(450, 250), ImGuiCond_Always);
	if (currentTab == 2) ImGui::SetNextWindowSize(ImVec2(450, 200), ImGuiCond_Always);






	ImGui::Begin("SCHEMAWARE.xyz", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoCollapse);
	{
		SetCursorPosX((GetWindowSize().x - CalcTextSize("SCHEMAWARE.xyz").x) * 0.5f);
		ImGui::Text("SCHEMAWARE.xyz");

		Separator();

		if (BeginTabBar("mainTabs", ImGuiTabBarFlags_None))
		{
			if (BeginTabItem("Aimbot"))
			{
				currentTab = 0;

				Checkbox("Aimlock", &Settings::Aimbot);
				Checkbox("Team Check", &Settings::TeamcheckAim);
				Checkbox("Visible Check", &Settings::VisiblecheckAim);
				SliderFloat("Fov", &Settings::AimFov, 1.0f, 500.0, "%.3f s");
				SliderFloat("Smooth", &Settings::Smooth, 0.111f, 1.111, "%.3f s");
				Separator();
				Checkbox("Triggerbot", &Settings::Triggerbot);
				Checkbox("Team Check", &Settings::TriggerbotTeamCheck);
				SliderFloat("Delay First Shot", &Settings::DelayTriggerFirst, 0.001f, 1.0, "%.3f s");
				SliderFloat("Delay Between Shots", &Settings::DelayTriggerBetweenShots, 0.001f, 1.0, "%.3f s");
				EndTabItem();
			}

			if (BeginTabItem("Visuals"))
			{
				currentTab = 1;

				Checkbox("ESP", &Settings::Enable);
				Checkbox("Team", &Settings::Team);
				Checkbox("Box", &Settings::Box);
				Checkbox("Fill", &Settings::Fill);
				Checkbox("Name", &Settings::Name);
				Checkbox("Health", &Settings::Health);

				Separator();

				Checkbox("Fov", &Settings::FovChanger);

				if (Settings::FovChanger)
				{
					SliderFloat("Value", &Settings::FovChangerValue, 50.1f, 120.0, "%.3f s");
				}
				EndTabItem();
			}

			if (BeginTabItem("Misc"))
			{
				currentTab = 2;

				Checkbox("BunnyHop", &Settings::BunnyHop);

				if (Settings::BunnyHop)
				{
					SliderFloat("Delay", &Settings::BunnyDelay, 0.001f, 1.0, "%.3f s");
				}
				EndTabItem();
			}

			EndTabBar();
		}
	}
	ImGui::End();
}
