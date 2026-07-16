#include "MethodsAdvLab2.h"

#include "Sierpinski.h"

MethodsAdvLab2::MethodsAdvLab2()
{
}

MethodsAdvLab2::~MethodsAdvLab2()
{
}

#define WIDTH  640
#define HEIGHT 640

void MethodsAdvLab2::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsAdvLab2 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsAdvLab2::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetInnerBorder(0);

	layout->AppendGameWidget((new Sierpinski)->SetBackground(bg)->SetBorder(0));

	this->AppendGameWidget(layout);
}

void MethodsAdvLab2::End()
{

}

void MethodsAdvLab2::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsAdvLab2::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
