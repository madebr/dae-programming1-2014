#include <windows.h>

HINSTANCE s_HINSTANCE_strings = nullptr;

HINSTANCE GetStringsHinstance()
{
	return s_HINSTANCE_strings;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		s_HINSTANCE_strings = (HINSTANCE)hModule;
	default:
		;
	}

	return TRUE;
}
