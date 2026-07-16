#include <windows.h>

#include "Variables.h"

#include <GameWinMain.h>
#include <AbstractGameFactory.h>

HINSTANCE s_HINSTANCE_variables = nullptr;


HINSTANCE GetVariablesHinstance()
{
	return s_HINSTANCE_variables;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		s_HINSTANCE_variables = (HINSTANCE)hModule;
	default:
		;
	}
	return TRUE;
}
