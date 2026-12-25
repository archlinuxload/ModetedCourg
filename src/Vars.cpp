#include "Vars.h"

namespace
{
	std::string Folder()
	{
		char sExe[MAX_PATH] = {};
		GetModuleFileNameA(nullptr, sExe, MAX_PATH);
		std::string sDir = sExe;
		const size_t uSlash = sDir.find_last_of("\\/");
		if (uSlash != std::string::npos) sDir.resize(uSlash);
		return sDir + "\\ModeratedCourg";
	}

	std::string CfgPath() { return Folder() + "\\config.ini"; }
	std::string OffPath() { return Folder() + "\\offsets.ini"; }

	int GetInt(const char* sKey, int iDef) { return GetPrivateProfileIntA("Settings", sKey, iDef, CfgPath().c_str()); }
	float GetFloat(const char* sKey, float flDef)
	{
		char sBuf[64] = {};
		GetPrivateProfileStringA("Settings", sKey, "", sBuf, sizeof(sBuf), CfgPath().c_str());
		return sBuf[0] ? static_cast<float>(atof(sBuf)) : flDef;
	}
	void PutInt(const char* sKey, int iVal) { WritePrivateProfileStringA("Settings", sKey, std::to_string(iVal).c_str(), CfgPath().c_str()); }
	void PutFloat(const char* sKey, float flVal) { WritePrivateProfileStringA("Settings", sKey, std::to_string(flVal).c_str(), CfgPath().c_str()); }
}

void Config::Load()
{
	CreateDirectoryA(Folder().c_str(), nullptr);

	Vars.MenuKey = GetInt("MenuKey", VK_INSERT);
	Vars.AimKey = GetInt("AimKey", VK_XBUTTON2);
	Vars.bAimbot = GetInt("Aimbot", 0) != 0;
	Vars.bAimOnKey = GetInt("AimOnKey", 0) != 0;
	Vars.bHeadOnly = GetInt("HeadOnly", 1) != 0;
	Vars.bSilent = GetInt("Silent", 0) != 0;
	Vars.bIgnoreTeam = GetInt("IgnoreTeam", 1) != 0;
	Vars.AimFov = GetFloat("AimFov", 40.f);
	Vars.AimSmooth = GetFloat("AimSmooth", 0.f);
	Vars.bTriggerbot = GetInt("Triggerbot", 0) != 0;
	Vars.TriggerRadius = GetFloat("TriggerRadius", 14.f);
	Vars.TriggerDelay = GetInt("TriggerDelay", 40);
	Vars.bNoRecoil = GetInt("NoRecoil", 0) != 0;
	Vars.bNoVisualRecoil = GetInt("NoVisualRecoil", 1) != 0;
	Vars.bESP = GetInt("ESP", 1) != 0;
	Vars.bESPBox = GetInt("ESPBox", 1) != 0;
	Vars.bESPName = GetInt("ESPName", 1) != 0;
	Vars.bESPHealth = GetInt("ESPHealth", 1) != 0;
	Vars.bESPDistance = GetInt("ESPDistance", 1) != 0;
	Vars.bBhop = GetInt("Bhop", 0) != 0;
	Vars.BoxColor = { 1.f, 0.59f, 0.16f, 1.f };

	// Ручные переопределения оффсетов под другую сборку GMod x64.
	FILE* pFile = fopen(OffPath().c_str(), "r");
	if (pFile)
	{
		char sLine[256] = {};
		while (fgets(sLine, sizeof(sLine), pFile))
		{
			std::string s = sLine;
			while (!s.empty() && (s.back() == '\r' || s.back() == '\n')) s.pop_back();
			const size_t uEq = s.find('=');
			if (uEq == std::string::npos) continue;
			const uint32_t uVal = static_cast<uint32_t>(strtoul(s.c_str() + uEq + 1, nullptr, 0));
			if (!uVal) continue;
			const std::string sKey = s.substr(0, uEq);
			if (sKey == "vecOrigin") Vars.Offsets.vecOrigin = uVal;
			else if (sKey == "vecViewOffset") Vars.Offsets.vecViewOffset = uVal;
			else if (sKey == "iHealth") Vars.Offsets.iHealth = uVal;
			else if (sKey == "iTeamNum") Vars.Offsets.iTeamNum = uVal;
			else if (sKey == "fFlags") Vars.Offsets.fFlags = uVal;
			else if (sKey == "vecVelocity") Vars.Offsets.vecVelocity = uVal;
			else if (sKey == "vecPunchAngle") Vars.Offsets.vecPunchAngle = uVal;
			else if (sKey == "lifeState") Vars.Offsets.lifeState = uVal;
			else if (sKey == "hActiveWeapon") Vars.Offsets.hActiveWeapon = uVal;
			else if (sKey == "nTickBase") Vars.Offsets.nTickBase = uVal;
			else if (sKey == "bDormant") Vars.Offsets.bDormant = uVal;
			else if (sKey == "iClip1") Vars.Offsets.iClip1 = uVal;
		}
		fclose(pFile);
	}
}

void Config::Save()
{
	PutInt("MenuKey", Vars.MenuKey);
	PutInt("AimKey", Vars.AimKey);
	PutInt("Aimbot", Vars.bAimbot);
	PutInt("AimOnKey", Vars.bAimOnKey);
	PutInt("HeadOnly", Vars.bHeadOnly);
	PutInt("Silent", Vars.bSilent);
	PutInt("IgnoreTeam", Vars.bIgnoreTeam);
	PutFloat("AimFov", Vars.AimFov);
	PutFloat("AimSmooth", Vars.AimSmooth);
	PutInt("Triggerbot", Vars.bTriggerbot);
	PutFloat("TriggerRadius", Vars.TriggerRadius);
	PutInt("TriggerDelay", Vars.TriggerDelay);
	PutInt("NoRecoil", Vars.bNoRecoil);
	PutInt("NoVisualRecoil", Vars.bNoVisualRecoil);
	PutInt("ESP", Vars.bESP);
	PutInt("ESPBox", Vars.bESPBox);
	PutInt("ESPName", Vars.bESPName);
	PutInt("ESPHealth", Vars.bESPHealth);
	PutInt("ESPDistance", Vars.bESPDistance);
	PutInt("Bhop", Vars.bBhop);
}
