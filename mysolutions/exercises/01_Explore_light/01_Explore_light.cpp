#include <GameWinMain.h>

#include <WinBase.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow)
{
	HINSTANCE hEngine , hExplore;
	int res;
	AGFactory *f;
	main_entry_t main_function;
	get_factory_ptr get_factory;

	hEngine = hExplore = nullptr;
	res = 1;
	f = nullptr;
	main_function = nullptr;
	get_factory = nullptr;

	hEngine = LoadLibrary(TEXT("ImprovedDaeEngine.dll"));
	if (!hEngine)
		goto end;

	main_function = main_entry_t(GetProcAddress(hEngine, MAIN_DLL_STR));
	if (!main_function)
		goto end;

	hExplore = LoadLibrary(TEXT("01_Explore.dll"));
	if (!hExplore)
		goto end;

	get_factory = get_factory_ptr(GetProcAddress(hExplore, "GeFactory"));
	if (!get_factory)
		goto end;

	f = get_factory();
	if (!f)
		goto end;

	res = main_function(hInstance, hPrevInstance, szCmdLine, iCmdShow, f);
	delete f;
end:
	if (hEngine)
		FreeLibrary(hEngine);
	if (hExplore)
		FreeLibrary(hExplore);
	return res;
}
