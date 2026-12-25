#pragma once
#include "Common.h"

class Core
{
public:
	void Load();
	void Loop();
	void Unload();
	void Shutdown() { m_bUnload = true; }

private:
	bool m_bUnload = false;
};

inline Core g_Core;
