#include <windows.h>

#include <ExploreFactory.h>
#include <GameWinMain.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow)
{
	auto *factory = new ExploreFactory;
	int res = Main(hInstance, hPrevInstance, szCmdLine, iCmdShow, factory);
	delete factory;
	return res;
}
