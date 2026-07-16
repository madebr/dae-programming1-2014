#include <Strings.h>

#include <windows.h>
#include <StringsFactory.h>
#include <GameWinMain.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow)
{
	auto *factory = new StringsFactory;
	int res = Main(hInstance, hPrevInstance, szCmdLine, iCmdShow, factory);
	delete factory;
}
