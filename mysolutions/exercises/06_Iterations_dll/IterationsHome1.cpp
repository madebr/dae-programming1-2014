#include "IterationsHome1.h"

#include "Squares.h"
#include "Stairs.h"
#include "Spirals.h"

IterationsHome1::IterationsHome1()
{
}

IterationsHome1::~IterationsHome1()
{
}

#define WIDTH  608
#define HEIGHT 451

void IterationsHome1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("IterationsHome1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void IterationsHome1::Start()
{
	int border = 4;

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetBorder(border);
	layout->SetInnerBorder(4);

	layout->AppendGameWidget((new Squares));
	layout->AppendGameWidget((new Stairs));
	layout->AppendGameWidget((new Spirals));

	this->AppendGameWidget(layout);
}

void IterationsHome1::End()
{

}

void IterationsHome1::Tick(double deltaTime)
{
}

void IterationsHome1::Draw(RECT rect)
{

}
