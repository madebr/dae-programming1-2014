#include "MethodsAdd2.h"

#include "DrawLinearGradient.h"


MethodsAdd2::MethodsAdd2()
{
}

MethodsAdd2::~MethodsAdd2()
{
}

#define WIDTH  640
#define HEIGHT 640

void MethodsAdd2::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsAdd2 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsAdd2::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new VGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });

	layout->SetBorder(10);
	layout->SetInnerBorder(10);

	unsigned iWidth = 400;
	unsigned iHeight = 30;

	layout->AppendGameWidget(new DrawLinearGradient(iWidth, iHeight, RED, GREEN));
	layout->AppendGameWidget(new DrawLinearGradient(iWidth, iHeight, RED, BLUE));
	layout->AppendGameWidget(new DrawLinearGradient(iWidth, iHeight, BLUE, RED));
	layout->AppendGameWidget(new DrawLinearGradient(iWidth, iHeight, YELLOW, BLUE));
	layout->AppendGameWidget(new DrawLinearGradient(iWidth, iHeight, CYAN, RED));
	layout->AppendGameWidget(new DrawLinearGradient(iWidth, iHeight, MAGENTA, GREEN));

	this->AppendGameWidget(layout);

	EnableResizeToContent(true);
}

void MethodsAdd2::End()
{

}

void MethodsAdd2::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsAdd2::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
