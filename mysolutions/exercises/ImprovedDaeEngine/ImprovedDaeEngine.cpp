#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <crtdbg.h>

unsigned counter = 0;
HINSTANCE s_HINSTANCE_improvedDAeEngine = nullptr;

HINSTANCE GetExploreHinstance()
{
	return s_HINSTANCE_improvedDAeEngine;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		if (!counter)
			s_HINSTANCE_improvedDAeEngine = (HINSTANCE)hModule;
		_ASSERT(s_HINSTANCE_improvedDAeEngine == hModule);
		counter++;
		break;
	case DLL_PROCESS_DETACH:
		counter--;
		if (!counter)
			s_HINSTANCE_improvedDAeEngine = nullptr;
		break;
	default:
		break;
	}
	return TRUE;
}
