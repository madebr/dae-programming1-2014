#include "StringLab.h"		

#include "Interest.h"
#include "StringFinder.h"
#include "Cutter.h"
#include "ColorSquare.h"

StringLab::StringLab() :
	ImprovedAbstractGame()
{
}

StringLab::~StringLab()																						
{
}

void StringLab::Initialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("StringLab - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(640);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void StringLab::Start()
{
	auto const ge = GameEngine::GetSingleton();

	auto gw0 = AppendGameWidget((new Interest)->EnableDrawBounds(true)->SetOuterBounds(POINT{ 0, 0 }, POINT{ 300, 150 })->SetBorder(5));

	auto gw1 = AppendGameWidget((new StringFinder)->EnableDrawBounds(true)->SetOuterBounds(POINT{ 0, 150 }, POINT{ 300, 150 })->SetBorder(5));
	
	auto gw2 = AppendGameWidget((new Cutter)->EnableDrawBounds(true)->SetOuterBounds(POINT{ 0, 300 }, POINT{ 300, ge->GetHeight() - 300})->SetBorder(5));

	auto gw3 = AppendGameWidget((new ColorSquare)->EnableDrawBounds(true)->SetBorder(0)->SetOuterBounds(POINT{ 300, 0 }, POINT{ge->GetWidth() - 300, ge->GetHeight()}));
}

void StringLab::Tick(double deltaTime)
{
}

void StringLab::Draw(RECT rect)
{
}

void StringLab::End()
{
}
