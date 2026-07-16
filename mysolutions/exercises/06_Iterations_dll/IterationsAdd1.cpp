#include "IterationsAdd1.h"

#include "MatchesGame.h"

IterationsAdd1::IterationsAdd1()
{
}

IterationsAdd1::~IterationsAdd1()
{
}

#define WIDTH  314
#define HEIGHT 217

void IterationsAdd1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("IterationsAdd1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void IterationsAdd1::Start()
{
	int border = 4;
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetBorder(border);
	layout->SetInnerBorder(4);

	layout->AppendGameWidget((new MatchesGame)->SetBackground(bg)->SetBorder(4));

	this->AppendGameWidget(layout);
}

void IterationsAdd1::End()
{

}

void IterationsAdd1::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void IterationsAdd1::Draw(RECT rect)
{

}
