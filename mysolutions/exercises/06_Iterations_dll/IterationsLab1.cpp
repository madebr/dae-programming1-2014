#include "IterationsLab1.h"

#include "LUT.h"
#include "WordReverse.h"
#include "SumOfNumbers.h"
#include "Factorial.h"
#include "SavingsAccount.h"

IterationsLab1::IterationsLab1()
{
}


IterationsLab1::~IterationsLab1()
{
}

#define WIDTH  690
#define HEIGHT 346

void IterationsLab1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("IterationsLab1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void IterationsLab1::Start()
{
	int border = 4;
	COLOR bg{ 255, 255, 255 };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetBorder(border);
	layout->SetInnerBorder(4);

	layout->AppendGameWidget((new AlphabetLUT)->SetBackground(bg)->SetBorder(4));

	GameWidgetLayout *vlayout = new VGameWidgetLayout;
	vlayout->AppendGameWidget((new CosSineLUT)->SetBackground(bg)->SetBorder(4));
	vlayout->AppendGameWidget((new WordReverse)->SetBackground(bg)->SetBorder(4));
	layout->AppendGameWidget(vlayout);

	vlayout = new VGameWidgetLayout;
	vlayout->AppendGameWidget((new SumOfNumbers)->SetBackground(bg)->SetBorder(4));
	vlayout->AppendGameWidget((new Factorial)->SetBackground(bg)->SetBorder(4));
	vlayout->AppendGameWidget((new SavingsAccount(1000, 2, 10))->SetBackground(bg)->SetBorder(4));
	layout->AppendGameWidget(vlayout);

	this->AppendGameWidget(layout);
}

void IterationsLab1::End()
{

}

void IterationsLab1::Tick(double deltaTime)
{

}

void IterationsLab1::Draw(RECT rect)
{

}
