#include "MethodsHome1.h"

#include <OverlayWidget.h>

#include "Methods.h"

#include "Sprite.h"
#include "MethodsResource.h"

MethodsHome1::MethodsHome1()
{
}

MethodsHome1::~MethodsHome1()
{
}

#define WIDTH  690
#define HEIGHT 163

void MethodsHome1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsHome1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsHome1::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });

	layout->SetBorder(5);
	layout->SetInnerBorder(10);

	std::shared_ptr<SharedSprite> sharedSprite(new SharedSprite(GetMethodsHinstance(), IDB_TIBO, 5, 5));
	sharedSprite->SetTransparencyColor(COLOR{ 227, 227, 227 });
	unsigned loop = 1;
	double t = 0, dt = double(loop) / 5;
	layout->AppendGameWidget(new Sprite(sharedSprite, loop, t));
	layout->AppendGameWidget(new Sprite(sharedSprite, loop, t+=dt));
	layout->AppendGameWidget(new Sprite(sharedSprite, loop, t += dt));
	layout->AppendGameWidget(new Sprite(sharedSprite, loop, t += dt));
	layout->AppendGameWidget(new Sprite(sharedSprite, loop, t += dt));

	this->AppendGameWidget(layout);
}

void MethodsHome1::End()
{

}

void MethodsHome1::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsHome1::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
