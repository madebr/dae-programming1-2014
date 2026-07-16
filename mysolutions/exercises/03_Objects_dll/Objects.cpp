#include <windows.h>

HINSTANCE s_HINSTANCE_objects = nullptr;

HINSTANCE GetObjectsHinstance()
{
	return s_HINSTANCE_objects;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		s_HINSTANCE_objects = (HINSTANCE)hModule;
	default:
		;
	}
	return TRUE;
}
