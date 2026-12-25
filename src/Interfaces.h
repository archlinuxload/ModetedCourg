#pragma once
#include "Common.h"
#include "Memory.h"

constexpr int MULTIPLAYER_BACKUP = 90;

struct CUserCmd
{
	int command_number = 0;
	int tick_count = 0;
	QAngle viewangles = {};
	float forwardmove = 0.f, sidemove = 0.f, upmove = 0.f;
	int buttons = 0;
	unsigned char impulse = 0;
	int weaponselect = 0, weaponsubtype = 0;
	int random_seed = 0;
	short mouse_x = 0, mouse_y = 0;
	bool hasbeenpredicted = false;
};

struct JoyAxis_t { unsigned int axis_flags = 0, axis_map = 0, control_map = 0; };

// Раскладка CInput из публичной GMod x64 SDK (nixware_x64).
struct CInput
{
	char pad[8] = {};
	bool mouse_initialized = false, mouse_active = false, joystick_advanced_init = false, had_joysticks = false;
	float accumulated_mouse_x_movement = 0.f, accumulated_mouse_y_movement = 0.f;
	float previous_mouse_x_position = 0.f, previous_mouse_y_position = 0.f;
	float remaining_joystick_sample_time = 0.f, keyboard_sample_time = 0.f;
	bool restore_spi = false;
	int orig_mouse_parms[3] = {}, new_mouse_parms[3] = {};
	bool check_mouse_param[3] = {};
	bool mouse_parms_valid = false;
	JoyAxis_t axes[6] = {};
	void* keys = nullptr;
	bool camera_intercepting_mouse = false, camera_in_third_person = false;
	bool camera_moving_with_mouse = false, camera_distance_move = false;
	int camera_old_x = 0, camera_old_y = 0, camera_x = 0, camera_y = 0;
	bool camera_is_orthographic = false;
	QAngle previous_view_angles = {};
	float last_forward_move = 0.f, previous_joystick_forward = 0.f;
	float previous_joystick_side = 0.f, previous_joystick_pitch = 0.f, previous_joystick_yaw = 0.f;
	CUserCmd* cmds = nullptr;
	void* verified_cmds = nullptr;

	CUserCmd* GetUserCmd(int iSequence) const
	{
		return cmds ? cmds + (iSequence % MULTIPLAYER_BACKUP) : nullptr;
	}
};

namespace I
{
	inline void* Client = nullptr;      // VClient017
	inline void* Engine = nullptr;      // VEngineClient015
	inline void* EntityList = nullptr;  // VClientEntityList003
	inline void* Panel = nullptr;       // VGUI_Panel009
	inline void* EngineVGui = nullptr;  // VEngineVGui001
	inline void* RenderView = nullptr;  // VEngineRenderView014
	inline void* ViewRender = nullptr;  // из паттерна client.dll
	inline void* Input = nullptr;       // из паттерна client.dll

	inline uintptr_t PresentFn = 0;     // gameoverlayrenderer64.dll
}

// Индексы vtable GMod x64 (проверено по публичной базе nixware_x64).
namespace V
{
	constexpr int CreateMove              = 21; // IBaseClientDLL
	constexpr int WriteUserCmdDeltaToBuffer = 23;
	constexpr int FrameStageNotify        = 35;
	constexpr int GetClientEntity         = 3;  // IClientEntityList
	constexpr int GetHighestEntityIndex   = 6;
	constexpr int GetScreenSize           = 5;  // IEngineClient
	constexpr int GetPlayerInfo           = 8;
	constexpr int GetLocalPlayer          = 12;
	constexpr int GetViewAngles           = 19;
	constexpr int SetViewAngles           = 20;
	constexpr int IsInGame                = 26;
	constexpr int IsConnected             = 27;
	constexpr int PaintTraverse           = 41; // IPanel
	constexpr int PanelGetName            = 36;
	constexpr int SetKeyboardInputEnabled = 31;
	constexpr int SetMouseInputEnabled    = 32;
	constexpr int GetMatricesForView      = 50; // IVRenderView
	constexpr int GetViewSetup            = 13; // IViewRender
	constexpr int EngineVGuiGetPanel      = 1;
	constexpr int EngineVGuiIsGameUIVisible = 2;
}

namespace Interfaces
{
	bool Init();
	void* Find(const char* sModule, const char* sName);
}

template <typename Ret, typename... Args>
inline Ret CallV(void* pObject, int iIndex, Args... args)
{
	using Fn = Ret(__fastcall*)(void*, Args...);
	auto pTable = static_cast<void**>(Memory::GetVTable(pObject));
	return reinterpret_cast<Fn>(pTable[iIndex])(pObject, args...);
}
