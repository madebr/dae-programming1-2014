#include "SelectionsHome1.h"

#include "GameEngine.h"
#include "SecondsToDays.h"
#include "SortTheNumbers.h"
#include "ChangeColorMouse.h"

#include "GameWidgetContainer.h"

SelectionsHome1::SelectionsHome1()
{
}


SelectionsHome1::~SelectionsHome1()
{
}

#define WIDTH 500
#define HEIGHT 148

void SelectionsHome1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("SelectionsHome1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void SelectionsHome1::Start()
{
	int border = 4;
	COLOR bg{ 200, 200, 200 };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetBorder(border);
	layout->SetInnerBorder(4);

	layout->AppendGameWidget((new SecondsToDays)->SetBackground(bg)->SetBorder(4));
	layout->AppendGameWidget((new SortTheNumbers)->SetBackground(bg)->SetBorder(4));
	layout->AppendGameWidget((new ChangeColorMouse)->SetBorder(0));

	this->AppendGameWidget(layout);
}

void SelectionsHome1::End()
{

}

void SelectionsHome1::Tick(double deltaTime)
{

}

void SelectionsHome1::Draw(RECT rect)
{

}
