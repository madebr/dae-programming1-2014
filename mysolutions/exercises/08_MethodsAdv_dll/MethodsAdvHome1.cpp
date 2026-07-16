#include "MethodsAdvHome1.h"

#include "RotatingPentagram.h"

MethodsAdvHome1::MethodsAdvHome1()
{
}

MethodsAdvHome1::~MethodsAdvHome1()
{
}

#define WIDTH  800
#define HEIGHT 480

void MethodsAdvHome1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsAdvHome1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsAdvHome1::Start()
{
	{
#define RADIUS1 100
	auto p = new RotatingPentagram(5, RADIUS1, 1., RED);
	p->SetOuterBounds(POINT{ 0, 0 }, POINT{ static_cast<LONG>(2.2*RADIUS1), static_cast<LONG>(2.2*RADIUS1) });
	this->AppendGameWidget(p);
	}

	{
#define RADIUS2 150
		auto p = new RotatingPentagram(5, RADIUS2, 3., GREEN);
		p->SetOuterBounds(POINT{ RADIUS1, RADIUS1 }, POINT{ static_cast<LONG>(2.2*RADIUS2), static_cast<LONG>(2.2*RADIUS2) });
		this->AppendGameWidget(p);
	}

	{
#define RADIUS3 200
		auto p = new RotatingPentagram(5, RADIUS3, 6., YELLOW);
		p->SetOuterBounds(POINT{ RADIUS1 + RADIUS2 + RADIUS2, RADIUS1 / 2 }, POINT{ static_cast<LONG>(2.2*RADIUS2), static_cast<LONG>(2.2*RADIUS2) });
		this->AppendGameWidget(p);
	}

}

void MethodsAdvHome1::End()
{

}

void MethodsAdvHome1::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsAdvHome1::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
	ge->DrawSolidBackground(BLACK);
}
