#include "IterationsLab2.h"

#include "RandomEllipses.h"

IterationsLab2::IterationsLab2()
{
}

IterationsLab2::~IterationsLab2()
{
}

#define WIDTH  640
#define HEIGHT 480

void IterationsLab2::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("IterationsLab2 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void IterationsLab2::Start()
{
	int border = 0;
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetBorder(border);
	layout->SetInnerBorder(0);

	layout->AppendGameWidget((new RandomEllipses)->SetBackground(bg)->SetBorder(0));
	this->AppendGameWidget(layout);
}

void IterationsLab2::End()
{

}

void IterationsLab2::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void IterationsLab2::Draw(RECT rect)
{

}
