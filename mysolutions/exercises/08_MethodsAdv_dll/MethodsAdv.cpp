#include <windows.h>

HINSTANCE s_HINSTANCE_methodsAdb = nullptr;

HINSTANCE GetMethodsAdvHinstance()
{
	return s_HINSTANCE_methodsAdb;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		s_HINSTANCE_methodsAdb = (HINSTANCE)hModule;
	default:
		;
	}
	return TRUE;
}
