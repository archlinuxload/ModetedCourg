#include "Menu.h"
#include "Vars.h"

namespace
{
	bool g_bOpen = false;
	bool g_bLastKey = false;
	int g_iTab = 0;
	ImVec4 Accent() { return { 1.f, 0.59f, 0.16f, 1.f }; }
}

bool Menu::IsOpen() { return g_bOpen; }

void Menu::Render()
{
	const bool bKey = (GetAsyncKeyState(Vars.MenuKey) & 0x8000) != 0;
	if (bKey && !g_bLastKey) g_bOpen = !g_bOpen;
	g_bLastKey = bKey;

	if (g_bOpen)
	{
		ImGui::SetNextWindowSize({ 560.f, 440.f }, ImGuiCond_FirstUseEver);
		ImGui::Begin("ModeratedCourg", &g_bOpen, ImGuiWindowFlags_NoCollapse);
		ImGui::PushStyleColor(ImGuiCol_Button, Accent());
		const char* aTabs[] = { "AIMBOT", "VISUALS", "MISC", "CONFIG" };
		for (int i = 0; i < 4; i++)
		{
			if (i) ImGui::SameLine();
			if (ImGui::Button(aTabs[i], { 130.f, 28.f })) g_iTab = i;
		}
		ImGui::PopStyleColor();
		ImGui::Separator();

		if (g_iTab == 0)
		{
			ImGui::Checkbox("Aimbot", &Vars.bAimbot);
			ImGui::Checkbox("Aim on key", &Vars.bAimOnKey);
			ImGui::Checkbox("Head only", &Vars.bHeadOnly);
			ImGui::Checkbox("Silent aim", &Vars.bSilent);
			ImGui::Checkbox("Ignore team", &Vars.bIgnoreTeam);
			ImGui::SliderFloat("FOV (px)", &Vars.AimFov, 2.f, 120.f);
			ImGui::SliderFloat("Smooth", &Vars.AimSmooth, 0.f, 10.f);
			ImGui::Separator();
			ImGui::Checkbox("Triggerbot", &Vars.bTriggerbot);
			ImGui::SliderFloat("Trigger radius", &Vars.TriggerRadius, 2.f, 50.f);
			ImGui::SliderInt("Trigger delay (ms)", &Vars.TriggerDelay, 0, 250);
			ImGui::Checkbox("No recoil", &Vars.bNoRecoil);
		}
		else if (g_iTab == 1)
		{
			ImGui::Checkbox("Enable ESP", &Vars.bESP);
			ImGui::Checkbox("Box ESP", &Vars.bESPBox);
			ImGui::Checkbox("Name ESP", &Vars.bESPName);
			ImGui::Checkbox("Health bar", &Vars.bESPHealth);
			ImGui::Checkbox("Distance", &Vars.bESPDistance);
			ImGui::ColorEdit4("Box color", &Vars.BoxColor.r);
			ImGui::Separator();
			ImGui::Checkbox("No visual recoil", &Vars.bNoVisualRecoil);
		}
		else if (g_iTab == 2)
		{
			ImGui::Checkbox("Bunny hop", &Vars.bBhop);
			ImGui::TextUnformatted("F1 bhop | F2 aim | F3 ESP | INSERT menu | F11 unload");
		}
		else
		{
			if (ImGui::Button("Save config", { 140.f, 30.f })) Config::Save();
			ImGui::SameLine();
			if (ImGui::Button("Load config", { 140.f, 30.f })) Config::Load();
			ImGui::TextUnformatted("Config: ModeratedCourg\\config.ini");
			ImGui::TextUnformatted("Offsets: ModeratedCourg\\offsets.ini");
		}
		ImGui::End();
	}

	ImDrawList* pDraw = ImGui::GetForegroundDrawList();
	pDraw->AddText({ 10.f, 10.f }, ImGui::ColorConvertFloat4ToU32(Accent()),
		"MODERATEDCOURG  [INSERT] MENU  [F1] BHOP  [F2] AIM  [F3] ESP");
}
