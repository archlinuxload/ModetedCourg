#pragma once
#include "Common.h"
#include "Interfaces.h"

constexpr int IN_ATTACK = 1 << 0;
constexpr int IN_JUMP   = 1 << 1;

namespace Features
{
	void UpdateMatrix();
	void CreateMove(int iSequence, float flFrametime, bool bActive);
	void Draw(ImDrawList* pDraw);
	bool WorldToScreen(const Vec3& vWorld, ImVec2& vOut);
	void HandleKeys();
}
