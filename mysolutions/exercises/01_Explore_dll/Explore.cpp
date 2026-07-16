#include <windows.h>

#include "ExploreFactory.h"

#include <GameWinMain.h>

HINSTANCE s_HINSTANCE_explore = nullptr;

HINSTANCE GetExploreHinstance()
{
	return s_HINSTANCE_explore;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		s_HINSTANCE_explore = (HINSTANCE)hModule;
	default:
		;
	}
	return TRUE;
}
