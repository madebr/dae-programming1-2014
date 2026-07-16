#include <Variables.h>

#include <VariablesFactory.h>
#include <GameWinMain.h>

#include <windows.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow)
{
	auto *factory = new VariablesFactory;
	int res = Main(hInstance, hPrevInstance, szCmdLine, iCmdShow, factory);
	delete factory;
	return res;
}
