#include "Features.h"
#include "Vars.h"

namespace
{
	D3DMATRIX g_mWorldToPixels = {};
	uint64_t g_uTargetSinceMs = 0;
	bool g_bHasMatrix = false;

	uint64_t NowMs()
	{
		return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
			std::chrono::steady_clock::now().time_since_epoch()).count());
	}

	template <typename T>
	T Read(void* pEntity, uint32_t uOffset)
	{
		if (!pEntity || !uOffset || uOffset > 0x10000)
			return T{};
		return *reinterpret_cast<const T*>(static_cast<const uint8_t*>(pEntity) + uOffset);
	}

	void* GetEntity(int iIndex)
	{
		return I::EntityList ? CallV<void*>(I::EntityList, V::GetClientEntity, iIndex) : nullptr;
	}

	Vec3 GetOrigin(void* pEnt) { return Read<Vec3>(pEnt, Vars.Offsets.vecOrigin); }
	Vec3 GetViewOffset(void* pEnt) { return Read<Vec3>(pEnt, Vars.Offsets.vecViewOffset); }
	Vec3 GetHead(void* pEnt) { return GetOrigin(pEnt) + GetViewOffset(pEnt); }
}

bool Features::WorldToScreen(const Vec3& vWorld, ImVec2& vOut)
{
	if (!g_bHasMatrix) return false;
	const auto& m = g_mWorldToPixels;
	const float w = vWorld.x * m.m[0][3] + vWorld.y * m.m[1][3] + vWorld.z * m.m[2][3] + m.m[3][3];
	if (w <= 0.001f) return false;
	const float x = vWorld.x * m.m[0][0] + vWorld.y * m.m[1][0] + vWorld.z * m.m[2][0] + m.m[3][0];
	const float y = vWorld.x * m.m[0][1] + vWorld.y * m.m[1][1] + vWorld.z * m.m[2][1] + m.m[3][1];
	vOut.x = x / w;
	vOut.y = y / w;
	return std::isfinite(vOut.x) && std::isfinite(vOut.y);
}

void Features::UpdateMatrix()
{
	if (!I::ViewRender || !I::RenderView)
		return;
	void* pSetup = CallV<void*>(I::ViewRender, V::GetViewSetup);
	if (!pSetup)
		return;
	D3DMATRIX w2v = {}, v2p = {}, w2p = {};
	CallV<void>(I::RenderView, V::GetMatricesForView, pSetup, &w2v, &v2p, &w2p, &g_mWorldToPixels);
	g_bHasMatrix = true;
}

void Features::HandleKeys()
{
	static bool aLast[3] = {};
	static const int aKeys[3] = { VK_F1, VK_F2, VK_F3 };
	bool* aVars[3] = { &Vars.bBhop, &Vars.bAimbot, &Vars.bESP };
	for (int i = 0; i < 3; i++)
	{
		const bool bDown = (GetAsyncKeyState(aKeys[i]) & 0x8000) != 0;
		if (bDown && !aLast[i]) { *aVars[i] = !*aVars[i]; Config::Save(); }
		aLast[i] = bDown;
	}
}

void Features::CreateMove(int iSequence, float flFrametime, bool bActive)
{
	(void)flFrametime; (void)bActive;
	CUserCmd* pCmd = I::Input ? reinterpret_cast<CInput*>(I::Input)->GetUserCmd(iSequence) : nullptr;
	if (!pCmd || !pCmd->command_number || !I::Engine || !I::Client)
		return;

	const int iLocal = CallV<int>(I::Engine, V::GetLocalPlayer);
	void* pLocal = GetEntity(iLocal);
	if (!pLocal)
		return;
	if (Read<uint8_t>(pLocal, Vars.Offsets.lifeState) != 0)
		return;

	const int iFlags = Read<int>(pLocal, Vars.Offsets.fFlags);
	const Vec3 vPunch = Read<Vec3>(pLocal, Vars.Offsets.vecPunchAngle);

	if (Vars.bBhop && (pCmd->buttons & IN_JUMP) && !(iFlags & 1))
		pCmd->buttons &= ~IN_JUMP;

	if (Vars.bNoVisualRecoil || Vars.bNoRecoil)
	{
		pCmd->viewangles.x -= vPunch.x * 2.f;
		pCmd->viewangles.y -= vPunch.y * 2.f;
		ClampAngles(pCmd->viewangles);
	}

	if (!Vars.bAimbot && !Vars.bTriggerbot)
		return;

	int iW = 0, iH = 0;
	CallV<void>(I::Engine, V::GetScreenSize, &iW, &iH);
	const ImVec2 vCenter = { iW * 0.5f, iH * 0.5f };
	const Vec3 vLocalOrigin = GetOrigin(pLocal);
	const Vec3 vLocalEye = GetHead(pLocal);
	const int iLocalTeam = Read<int>(pLocal, Vars.Offsets.iTeamNum);

	float flBest = Vars.AimFov;
	Vec3 vBestHead = {};
	bool bOnTarget = false;

	const int iMax = static_cast<int>(CallV<size_t>(I::EntityList, V::GetHighestEntityIndex));
	for (int i = 1; i <= std::min(iMax, 2048); i++)
	{
		void* pEnt = GetEntity(i);
		if (!pEnt || pEnt == pLocal || Read<uint8_t>(pEnt, Vars.Offsets.bDormant))
			continue;
		if (Read<int>(pEnt, Vars.Offsets.iHealth) <= 0)
			continue;
		if (Vars.bIgnoreTeam && iLocalTeam && Read<int>(pEnt, Vars.Offsets.iTeamNum) == iLocalTeam)
			continue;

		const Vec3 vHead = GetHead(pEnt);
		ImVec2 vScreen = {};
		if (!WorldToScreen(vHead, vScreen))
			continue;
		const float flDist = sqrtf((vScreen.x - vCenter.x) * (vScreen.x - vCenter.x)
			+ (vScreen.y - vCenter.y) * (vScreen.y - vCenter.y));
		if (flDist < flBest)
		{
			flBest = flDist;
			vBestHead = vHead;
		}
		if (flDist <= Vars.TriggerRadius)
			bOnTarget = true;
	}

	if (bOnTarget)
	{
		const uint64_t uNow = NowMs();
		if (!g_uTargetSinceMs) g_uTargetSinceMs = uNow;
		if (uNow - g_uTargetSinceMs >= static_cast<uint64_t>(Vars.TriggerDelay))
			pCmd->buttons |= IN_ATTACK;
	}
	else g_uTargetSinceMs = 0;

	if (Vars.bAimbot && vBestHead.x != 0.f && (!Vars.bAimOnKey || GetAsyncKeyState(Vars.AimKey) & 0x8000))
	{
		const QAngle vTarget = CalcAngle(vLocalEye, vBestHead);
		QAngle vNew = pCmd->viewangles;
		if (Vars.AimSmooth <= 0.f || Vars.bSilent)
			vNew = vTarget;
		else
		{
			const float flT = 1.f / (Vars.AimSmooth + 1.f);
			vNew.x += (vTarget.x - vNew.x) * flT;
			vNew.y += (vTarget.y - vNew.y) * flT;
		}
		ClampAngles(vNew);
		if (Vars.bSilent)
			CallV<void>(I::Engine, V::SetViewAngles, &vNew);
		else
			pCmd->viewangles = vNew;
	}
	(void)vLocalOrigin;
}

void Features::Draw(ImDrawList* pDraw)
{
	if (!Vars.bESP || !g_bHasMatrix)
		return;

	const int iLocal = CallV<int>(I::Engine, V::GetLocalPlayer);
	void* pLocal = GetEntity(iLocal);
	const int iLocalTeam = pLocal ? Read<int>(pLocal, Vars.Offsets.iTeamNum) : 0;
	const Vec3 vLocalOrigin = pLocal ? GetOrigin(pLocal) : Vec3{};
	const ImU32 uColor = ImGui::ColorConvertFloat4ToU32({ Vars.BoxColor.r, Vars.BoxColor.g, Vars.BoxColor.b, Vars.BoxColor.a });

	const int iMax = static_cast<int>(CallV<size_t>(I::EntityList, V::GetHighestEntityIndex));
	for (int i = 1; i <= std::min(iMax, 2048); i++)
	{
		void* pEnt = GetEntity(i);
		if (!pEnt || pEnt == pLocal || Read<uint8_t>(pEnt, Vars.Offsets.bDormant))
			continue;
		const int iHealth = Read<int>(pEnt, Vars.Offsets.iHealth);
		if (iHealth <= 0)
			continue;
		const int iTeam = Read<int>(pEnt, Vars.Offsets.iTeamNum);
		if (iTeam == iLocalTeam && iLocalTeam != 0)
			continue;

		const Vec3 vOrigin = GetOrigin(pEnt);
		const Vec3 vHead = GetHead(pEnt);
		ImVec2 vFeet, vTop;
		if (!WorldToScreen(vOrigin, vFeet) || !WorldToScreen(vHead, vTop))
			continue;
		const float flH = std::abs(vFeet.y - vTop.y);
		if (flH < 10.f) continue;
		const float flW = flH * 0.32f;
		const ImVec2 vMin = { vTop.x - flW * 0.5f, vTop.y };
		const ImVec2 vMax = { vTop.x + flW * 0.5f, vFeet.y };

		if (Vars.bESPBox)
			pDraw->AddRect(vMin, vMax, uColor, 0.f, ImDrawFlags_None, 1.5f);
		if (Vars.bESPName)
			pDraw->AddText({ vMin.x, vMin.y - 14.f }, uColor, std::format("Entity {}", i).c_str());
		if (Vars.bESPHealth)
		{
			const float flFrac = std::clamp(float(iHealth) / 100.f, 0.f, 1.f);
			pDraw->AddRectFilled({ vMin.x - 6.f, vMin.y }, { vMin.x - 3.f, vMax.y }, IM_COL32(30, 30, 30, 220));
			pDraw->AddRectFilled({ vMin.x - 6.f, vMax.y - (vMax.y - vMin.y) * flFrac }, { vMin.x - 3.f, vMax.y }, IM_COL32(80, 230, 100, 240));
		}
		if (Vars.bESPDistance)
		{
			const float flDist = sqrtf((vOrigin.x - vLocalOrigin.x) * (vOrigin.x - vLocalOrigin.x)
				+ (vOrigin.y - vLocalOrigin.y) * (vOrigin.y - vLocalOrigin.y)) * 0.01905f;
			pDraw->AddText({ vMax.x + 4.f, vMax.y - 14.f }, uColor, std::format("{:.0f}m", flDist).c_str());
		}
	}
}
