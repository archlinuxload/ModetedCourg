#include "Interfaces.h"

namespace
{
	using CreateInterfaceFn = void* (__stdcall*)(const char*, int*);

	void* FromInstruction(uintptr_t uInstr, int iDispOffset = 3)
	{
		const uintptr_t uPtr = Memory::RelativeToAbsolute(uInstr + iDispOffset);
		return uPtr ? *reinterpret_cast<void**>(uPtr) : nullptr;
	}
}

void* Interfaces::Find(const char* sModule, const char* sName)
{
	const auto pFn = reinterpret_cast<CreateInterfaceFn>(Memory::GetExport(sModule, "CreateInterface"));
	if (!pFn) return nullptr;
	int iCode = 0;
	return pFn(sName, &iCode);
}

bool Interfaces::Init()
{
	I::Client = Find("client.dll", "VClient017");
	I::Engine = Find("engine.dll", "VEngineClient015");
	I::EntityList = Find("client.dll", "VClientEntityList003");
	I::Panel = Find("vgui2.dll", "VGUI_Panel009");
	I::EngineVGui = Find("engine.dll", "VEngineVGui001");
	I::RenderView = Find("engine.dll", "VEngineRenderView014");

	if (const uintptr_t uInput = Memory::FindPattern("client.dll", "48 8B 0D ? ? ? ? 48 8B 01 48 FF A0 90 00 00 00"))
		I::Input = FromInstruction(uInput, 3);

	if (const uintptr_t uView = Memory::FindPattern("client.dll", "48 8B 0D ? ? ? ? 48 8B 01 FF 50 18 48 8B 0D ? ? ? ? E8 ? ? ? ?"))
		I::ViewRender = FromInstruction(uView, 3);

	I::PresentFn = Memory::FindPattern("gameoverlayrenderer64.dll",
		"48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 54 41 56 41 57 48 81 EC ? ? ? ? 4C 8B A4 24 ? ? ? ?");

	return I::Client && I::Engine && I::EntityList && I::Panel && I::EngineVGui && I::RenderView;
}
