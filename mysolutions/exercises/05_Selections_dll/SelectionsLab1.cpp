//-----------------------------------------------------------------
// Game File
// C++ Source - SelectionsLab1.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "SelectionsLab1.h"

#include "FpsWidget.h"

#include "LargestOfTwo.h"
#include "BallPoints.h"
#include "MonthOfTheYear.h"
#include "ExamScores.h"
#include "MovingImages.h"

//-----------------------------------------------------------------
// SelectionsLab1 methods																				
//-----------------------------------------------------------------

SelectionsLab1::SelectionsLab1()
{
	// nothing to create
}

SelectionsLab1::~SelectionsLab1()																						
{
	// nothing to destroy
}

#define WIDTH 350
#define HEIGHT 520

void SelectionsLab1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("SelectionsLab1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void SelectionsLab1::Start()
{
	auto *const ge = GameEngine::GetSingleton();
	int border = 5;
	const int grey = 200;
	COLOR bg = COLOR(grey, grey, grey, 255);

	GameWidgetLayout *layout1 = new VGameWidgetLayout;
	layout1->SetBorder(0);
	layout1->SetInnerBorder(border);

	layout1->AppendGameWidget((new LargestOfTwo)->SetBackground(bg)->SetBorder(border));
	layout1->AppendGameWidget((new BallPoints)->SetBackground(bg)->SetBorder(border));
	layout1->AppendGameWidget((new MonthOfTheYear)->SetBackground(bg)->SetBorder(border));

	GameWidgetLayout *layout2 = new HGameWidgetLayout;
	layout2->SetBorder(0);
	layout2->SetInnerBorder(border);

	layout2->AppendGameWidget(layout1);
	layout2->AppendGameWidget((new ExamScores)->SetBackground(bg)->SetBorder(border));

	GameWidgetLayout *layout3 = new VGameWidgetLayout;
	layout3->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout3->SetInnerBorder(border);
	layout3->SetBorder(border);

	layout3->AppendGameWidget(layout2);
	layout3->AppendGameWidget((new MovingImages)->SetBackground(bg)->SetBorder(border));
	layout3->AppendGameWidget((new FpsWidget())->EnableDrawBounds());

	this->AppendGameWidget(layout3);
}

void SelectionsLab1::End()
{
}

void SelectionsLab1::Tick(double deltaTime)
{
	auto *const ge = GameEngine::GetSingleton();
}

void SelectionsLab1::Draw(RECT rect)
{
	auto *const ge = GameEngine::GetSingleton();
}



