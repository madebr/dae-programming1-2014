#include "MethodsAdd1.h"

#include <OverlayWidget.h>
#include <TxtWidget.h>

#include "DrawQuadrangle.h"


MethodsAdd1::MethodsAdd1()
{
}

MethodsAdd1::~MethodsAdd1()
{
}

#define WIDTH  640
#define HEIGHT 640

void MethodsAdd1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsAdd1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsAdd1::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });

	layout->SetBorder(10);
	layout->SetInnerBorder(10);

	auto *quad1 = new DrawQuadrangle(true);
	quad1->SetMouseButton(0);
	quad1->SetColors(BLACK, BLACK);
	quad1->EnableDrawCircles(false);
	quad1->SetDepth(10);
	layout->AppendGameWidget(quad1);

	this->AppendGameWidget(layout);
}

void MethodsAdd1::End()
{

}

void MethodsAdd1::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsAdd1::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
