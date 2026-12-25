#include "Core.h"
#include "Interfaces.h"
#include "Vars.h"
#include "Hooks.h"
#include "Features.h"
#include <Psapi.h>

namespace
{
	void Log(const std::string& sText)
	{
		char sExe[MAX_PATH] = {};
		GetModuleFileNameA(nullptr, sExe, MAX_PATH);
		std::string sDir = sExe;
		const size_t uSlash = sDir.find_last_of("\\/");
		if (uSlash != std::string::npos) sDir.resize(uSlash);
		const std::string sPath = sDir + "\\ModeratedCourg";
		CreateDirectoryA(sPath.c_str(), nullptr);
		std::ofstream f(sPath + "\\load.log", std::ios::app);
		f << sText << "\n";
		OutputDebugStringA(sText.c_str());
		OutputDebugStringA("\n");
	}

	std::string ProcessName()
	{
		char sBuf[MAX_PATH] = {};
		HANDLE hProc = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, GetCurrentProcessId());
		if (hProc)
		{
			GetModuleBaseNameA(hProc, nullptr, sBuf, sizeof(sBuf));
			CloseHandle(hProc);
		}
		return sBuf;
	}
}

void Core::Load()
{
	if (_stricmp(ProcessName().c_str(), "gmod.exe") != 0)
	{
		Log("ModeratedCourg: wrong process (" + ProcessName() + "), expected gmod.exe");
		m_bUnload = true;
		return;
	}

	for (int i = 0; i < 120; i++)
	{
		if (GetModuleHandleA("client.dll") && GetModuleHandleA("engine.dll")
			&& GetModuleHandleA("vgui2.dll") && GetModuleHandleA("lua_shared.dll"))
			break;
		Sleep(500);
	}

	Config::Load();
	const bool bInterfaces = Interfaces::Init();
	const bool bHooks = bInterfaces ? Hooks::Init() : false;

	Log("ModeratedCourg load:");
	Log(std::string("  client=") + (I::Client ? "ok" : "missing"));
	Log(std::string("  engine=") + (I::Engine ? "ok" : "missing"));
	Log(std::string("  input=") + (I::Input ? "ok" : "missing"));
	Log(std::string("  viewrender=") + (I::ViewRender ? "ok" : "missing"));
	Log(std::string("  present=") + (I::PresentFn ? "ok" : "missing"));
	Log(std::string("  hooks=") + (bHooks ? "ok" : "failed"));
}

void Core::Loop()
{
	while (!m_bUnload)
	{
		Features::HandleKeys();
		if (GetAsyncKeyState(VK_F11) & 0x8000)
			break;
		Sleep(15);
	}
}

void Core::Unload()
{
	Config::Save();
	Hooks::Unload();
}
