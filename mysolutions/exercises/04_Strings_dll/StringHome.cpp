#include "StringHome.h"																				

#include "CashRegister.h"
#include "DigitImage.h"
#include "LetterImage.h"
#include "Calculator.h"
#include "Exam.h"
#include "BetweenSpaces.h"
#include "Addition.h"

StringHome::StringHome() :
	ImprovedAbstractGame()
{
}

StringHome::~StringHome()																						
{
}

void StringHome::Initialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("StringHome - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

#include <iostream>

void StringHome::Start()
{
	auto const ge = GameEngine::GetSingleton();
	int border = 15;
	RECT limits{border, border, ge->GetWidth() - border, ge->GetHeight() - border};

	POINT pos{ border, border };

	const POINT p0{ 200, 350 };
	auto gw0 = AppendGameWidget(new CashRegister);
	gw0->SetOuterBounds(POINT{ pos.x, pos.y }, POINT{p0.x, p0.y})->SetBorder(5);

	pos.y += p0.y;
	const POINT p1{ p0.x, (limits.bottom - limits.top - p0.y) / 2 };
	auto gw1 = AppendGameWidget(new DigitImage);
	gw1->SetOuterBounds(POINT{ pos.x, pos.y }, POINT{ p1.x, p1.y })->SetBorder(5);

	pos.y += p1.y;
	const POINT p2{ p1.x, p1.y };
	auto gw2 = AppendGameWidget(new LetterImage);
	gw2->SetOuterBounds(POINT{ pos.x, pos.y }, POINT{ p2.x, p2.y })->SetBorder(5);

	pos = { border + p0.x, border };
	const POINT p3{ 300, limits.bottom - limits.top };
	auto gw3 = AppendGameWidget((new Calculator)->EnableDrawBounds(true));
	gw3->SetBorder(40);
	gw3->SetOuterBounds(POINT{ pos.x, pos.y }, POINT{ p3.x, p3.y });

	pos.x += p3.x;
	const POINT p4{ 200, 150 };
	auto gw4 = AppendGameWidget(new Exam);
	gw4->SetOuterBounds(POINT{ pos.x, pos.y }, POINT{ p4.x, p4.y })->SetBorder(5);

	pos.y += p4.y;
	const POINT p5{ 300, 150 };
	auto gw5 = AppendGameWidget(new BetweenSpaces);
	gw5->SetOuterBounds(POINT{ pos.x, pos.y }, POINT{ p5.x, p5.y })->SetBorder(5);

	pos.y += p5.y;
	const POINT p6{ 300, 150 };
	auto gw6 = AppendGameWidget(new Addition);
	gw6->SetOuterBounds(POINT{ pos.x, pos.y }, POINT{ p6.x, p6.y })->SetBorder(5);
}

void StringHome::Tick(double deltaTime)
{
}

void StringHome::Draw(RECT rect)
{
}

void StringHome::End()
{
}
