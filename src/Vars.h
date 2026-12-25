#pragma once
#include "Common.h"

struct Offsets_t
{
	uint32_t vecOrigin = 0x428;
	uint32_t vecViewOffset = 0x13C;
	uint32_t iHealth = 0xC8;
	uint32_t iTeamNum = 0xD4;
	uint32_t fFlags = 0x440;
	uint32_t vecVelocity = 0x148;
	uint32_t vecPunchAngle = 0x2A08;
	uint32_t lifeState = 0xC7;
	uint32_t hActiveWeapon = 0x2940;
	uint32_t nTickBase = 0x2D58;
	uint32_t bDormant = 0x1FA;
	uint32_t iClip1 = 0x1C50; // DT_BaseCombatWeapon
};

struct Vars_t
{
	int MenuKey = VK_INSERT;
	int AimKey = VK_XBUTTON2;

	bool bAimbot = false;
	bool bAimOnKey = false;
	bool bHeadOnly = true;
	bool bSilent = false;
	bool bIgnoreTeam = true;
	float AimFov = 40.f;
	float AimSmooth = 0.f;

	bool bTriggerbot = false;
	float TriggerRadius = 14.f;
	int TriggerDelay = 40;

	bool bNoRecoil = false;
	bool bNoVisualRecoil = true;
	bool bESP = true;
	bool bESPBox = true;
	bool bESPName = true;
	bool bESPHealth = true;
	bool bESPDistance = true;
	bool bBhop = false;

	Color4 BoxColor = { 1.f, 0.59f, 0.16f, 1.f };
	Offsets_t Offsets = {};
};

inline Vars_t Vars;

namespace Config
{
	void Load();
	void Save();
}
