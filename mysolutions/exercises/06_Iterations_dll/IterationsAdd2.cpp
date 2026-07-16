#include "IterationsAdd2.h"

#include "WheelOfFortune.h"

IterationsAdd2::IterationsAdd2()
{
}

IterationsAdd2::~IterationsAdd2()
{
}

#define WIDTH  366
#define HEIGHT 97

void IterationsAdd2::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("IterationsAdd2 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void IterationsAdd2::Start()
{
	int border = 4;
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetBorder(border);
	layout->SetInnerBorder(4);

	layout->AppendGameWidget((new WheelOfFortune)->SetBackground(bg)->SetBorder(4));

	this->AppendGameWidget(layout);
}

void IterationsAdd2::End()
{

}

void IterationsAdd2::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void IterationsAdd2::Draw(RECT rect)
{

}
