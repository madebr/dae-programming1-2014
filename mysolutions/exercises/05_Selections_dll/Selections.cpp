#include "Selections.h"

HINSTANCE s_HINSTANCE_selections = nullptr;

HINSTANCE GetSelectionsHinstance()
{
	return s_HINSTANCE_selections;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		s_HINSTANCE_selections = (HINSTANCE)hModule;
		break;
	default:
		break;
	}
	return TRUE;
}
