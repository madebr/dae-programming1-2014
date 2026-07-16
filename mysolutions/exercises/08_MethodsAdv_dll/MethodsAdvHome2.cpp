#include "MethodsAdvHome2.h"

#include <OverlayWidget.h>
#include <SpaceWidget.h>

#include "TicTacToe.h"

#include "MethodsAdv.h"
#include "MethodsAdvResource.h"


MethodsAdvHome2::MethodsAdvHome2()
{
}

MethodsAdvHome2::~MethodsAdvHome2()
{
}

#define WIDTH 640
#define HEIGHT 480

void MethodsAdvHome2::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsAdvHome2 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsAdvHome2::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });

	auto o = new OverlayWidget();
	auto tic = new TicTacToe;
	tic->SetBackground(FULLYTRANSPARENT);
	o->AppendGameWidget(tic);
	o->AppendGameWidget(new SpaceWidget(1, 1, true, true));
	o->SetBackGroundBitmap(new Bitmap(GetMethodsAdvHinstance(), IDB_TICTACTOE));
	layout->AppendGameWidget(o);

	this->AppendGameWidget(layout);
}

void MethodsAdvHome2::End()
{

}

void MethodsAdvHome2::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsAdvHome2::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
