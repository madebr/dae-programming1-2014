#include "MethodsAdvAdd1.h"

#include "FractalTree.h"

MethodsAdvAdd1::MethodsAdvAdd1()
{
}

MethodsAdvAdd1::~MethodsAdvAdd1()
{
}

#define WIDTH  800
#define HEIGHT 400

void MethodsAdvAdd1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsAdvAdd1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsAdvAdd1::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetInnerBorder(0);

	layout->AppendGameWidget((new FractalTree)->SetBackground(bg)->SetBorder(0));

	this->AppendGameWidget(layout);
}

void MethodsAdvAdd1::End()
{

}

void MethodsAdvAdd1::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsAdvAdd1::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
