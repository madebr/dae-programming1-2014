#include <windows.h>

HINSTANCE s_HINSTANCE_methods = nullptr;

HINSTANCE GetMethodsHinstance()
{
	return s_HINSTANCE_methods;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		s_HINSTANCE_methods = (HINSTANCE)hModule;
	default:
		;
	}
	return TRUE;
}
