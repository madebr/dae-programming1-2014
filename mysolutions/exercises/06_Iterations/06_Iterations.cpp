#include <Iterations.h>

#include <windows.h>

#include <IterationsFactory.h>
#include <GameWinMain.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow)
{
	auto *factory = new IterationsFactory;
	int res = Main(hInstance, hPrevInstance, szCmdLine, iCmdShow, factory);
	delete factory;
	return res;
}
