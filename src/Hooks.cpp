#include "Hooks.h"
#include "Interfaces.h"
#include "Features.h"
#include "Menu.h"

namespace
{
	using PresentFn = HRESULT(__stdcall*)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
	using CreateMoveFn = void(__fastcall*)(void*, int, float, bool);
	using PaintTraverseFn = void(__fastcall*)(void*, uint64_t, bool, bool);

	PresentFn oPresent = nullptr;
	CreateMoveFn oCreateMove = nullptr;
	PaintTraverseFn oPaintTraverse = nullptr;

	WNDPROC oWndProc = nullptr;
	HWND hWindow = nullptr;
	bool bImGuiInit = false;

	HRESULT __stdcall HookedPresent(IDirect3DDevice9* pDevice, const RECT* pSrc, const RECT* pDst,
		HWND hWnd, const RGNDATA* pDirty)
	{
		if (!bImGuiInit)
		{
			ImGui::CreateContext();
			ImGui::StyleColorsDark();
			ImGui_ImplWin32_Init(hWindow ? hWindow : FindWindowW(L"Valve001", nullptr));
			ImGui_ImplDX9_Init(pDevice);
			bImGuiInit = true;
		}
		ImGui_ImplDX9_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		Menu::Render();
		Features::Draw(ImGui::GetForegroundDrawList());
		ImGui::EndFrame();
		ImGui::Render();
		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
		return oPresent(pDevice, pSrc, pDst, hWnd, pDirty);
	}

	void __fastcall HookedCreateMove(void* pThis, int iSequence, float flFrametime, bool bActive)
	{
		oCreateMove(pThis, iSequence, flFrametime, bActive);
		Features::CreateMove(iSequence, flFrametime, bActive);
	}

	void __fastcall HookedPaintTraverse(void* pThis, uint64_t uPanel, bool bForce, bool bAllow)
	{
		oPaintTraverse(pThis, uPanel, bForce, bAllow);
		if (const char* sName = CallV<const char*>(I::Panel, V::PanelGetName, uPanel))
		{
			if (std::strstr(sName, "MatSystemTopPanel"))
				Features::UpdateMatrix();
		}
	}

	LRESULT __stdcall HookedWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		if (Menu::IsOpen())
		{
			ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
			if (ImGui::GetIO().WantTextInput)
				return 1;
		}
		return CallWindowProc(oWndProc, hWnd, uMsg, wParam, lParam);
	}

	bool Hook(void* pTarget, void* pDetour, void** ppOriginal)
	{
		return pTarget && MH_CreateHook(pTarget, pDetour, ppOriginal) == MH_OK;
	}
}

bool Hooks::Init()
{
	if (MH_Initialize() != MH_OK)
		return false;

	hWindow = FindWindowW(L"Valve001", nullptr);
	if (hWindow)
		oWndProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(hWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(HookedWndProc)));

	if (I::Client)
		Hook(static_cast<void**>(Memory::GetVTable(I::Client))[V::CreateMove],
			reinterpret_cast<void*>(&HookedCreateMove), reinterpret_cast<void**>(&oCreateMove));
	if (I::Panel)
		Hook(static_cast<void**>(Memory::GetVTable(I::Panel))[V::PaintTraverse],
			reinterpret_cast<void*>(&HookedPaintTraverse), reinterpret_cast<void**>(&oPaintTraverse));
	if (I::PresentFn)
		Hook(reinterpret_cast<void*>(I::PresentFn),
			reinterpret_cast<void*>(&HookedPresent), reinterpret_cast<void**>(&oPresent));

	return MH_EnableHook(MH_ALL_HOOKS) == MH_OK;
}

void Hooks::Unload()
{
	if (bImGuiInit)
	{
		ImGui_ImplDX9_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
		bImGuiInit = false;
	}
	if (hWindow && oWndProc)
		SetWindowLongPtrW(hWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(oWndProc));
	MH_Uninitialize();
}
