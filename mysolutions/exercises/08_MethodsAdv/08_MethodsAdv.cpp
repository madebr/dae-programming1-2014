#include <MethodsAdv.h>

#include <windows.h>

#include <GameWinMain.h>
#include <MethodsAdvFactory.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow)
{
	auto *factory = new MethodsAdvFactory;
	int res = Main(hInstance, hPrevInstance, szCmdLine, iCmdShow, factory);
	delete factory;
	return res;
}
