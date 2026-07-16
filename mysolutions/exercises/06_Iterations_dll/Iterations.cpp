#include "Iterations.h"

HINSTANCE s_HINSTANCE_iterations = nullptr;

HINSTANCE GetIterationsHinstance()
{
	return s_HINSTANCE_iterations;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
		s_HINSTANCE_iterations = (HINSTANCE) hModule;
		break;
	default:
		break;
	}
	return TRUE;
}
