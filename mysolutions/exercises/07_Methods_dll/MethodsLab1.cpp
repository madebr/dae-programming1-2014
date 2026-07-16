#include "MethodsLab1.h"

#include <OverlayWidget.h>

#include "DrawSquares.h"
#include "DrawTriangles.h"
#include "DrawThreeTriangles.h"

#include "DrawLinearGradient.h"
#include "DrawRadialGradient.h"

#include "DrawDotGrid.h"

MethodsLab1::MethodsLab1()
{
}

MethodsLab1::~MethodsLab1()
{
}

#define WIDTH  710
#define HEIGHT 435

void MethodsLab1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsLab1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsLab1::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });

	layout->SetBorder(5);
	layout->SetInnerBorder(10);

	GameWidgetLayout *layout2 = new VGameWidgetLayout;
	layout2->SetInnerBorder(30);
	layout2->AppendGameWidget((new DrawSquares(100, 8))->SetBackground(bg)->SetBorder(0));
	layout2->AppendGameWidget((new DrawSquares(80, 5))->SetBackground(bg)->SetBorder(0));
	layout2->AppendGameWidget((new DrawSquares(60, 3))->SetBackground(bg)->SetBorder(0));
	layout2->AppendGameWidget((new DrawSquares(40, 3))->SetBackground(bg)->SetBorder(0));
	layout->AppendGameWidget(layout2);

	GameWidgetLayout *layout3 = new VGameWidgetLayout;
	layout3->SetInnerBorder(30);
	layout3->AppendGameWidget((new DrawTriangles(150, 200, 3)));
	layout3->AppendGameWidget((new DrawThreeTriangles(75)));
	layout->AppendGameWidget(layout3);

	GameWidgetLayout *layout4 = new VGameWidgetLayout;
	layout4->SetInnerBorder(30);
	layout4->AppendGameWidget((new DrawLinearGradient(200, 30, GREEN, BLUE)));
	layout4->AppendGameWidget((new DrawLinearGradient(200, 20, GREEN, BLUE)));
	layout4->AppendGameWidget((new DrawLinearGradient(200, 10, GREEN, BLUE)));

	layout4->AppendGameWidget((new DrawRadialGradient(75, GREEN, BLUE)));
	layout4->AppendGameWidget((new DrawRadialGradient(40, GREEN, BLUE)));
	layout->AppendGameWidget(layout4);

	GameWidgetLayout *layout5 = new VGameWidgetLayout;
	layout5->SetInnerBorder(30);

	layout5->AppendGameWidget((new DrawDotGrid(4, 5, 45, 20, RED)));

	auto *ow = new OverlayWidget;
	ow->AppendGameWidget(new DrawDotGrid(5, 4, 45, 20, GREEN));
	ow->AppendGameWidget(new DrawDotGrid(5, 4, 45, 10, BLUE));
	layout5->AppendGameWidget(ow);
	layout->AppendGameWidget(layout5);

	this->AppendGameWidget(layout);
}

void MethodsLab1::End()
{

}

void MethodsLab1::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsLab1::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
