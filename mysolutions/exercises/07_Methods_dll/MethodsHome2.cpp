#include "MethodsHome2.h"

#include <OverlayWidget.h>
#include <TxtWidget.h>

#include "DrawQuadrangle.h"
#include "DrawMeasurer.h"


MethodsHome2::MethodsHome2()
{
}

MethodsHome2::~MethodsHome2()
{
}

#define WIDTH  640
#define HEIGHT 480

void MethodsHome2::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsHome2 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsHome2::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new HGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });

	layout->SetBorder(5);
	layout->SetInnerBorder(10);

	auto *ow = new OverlayWidget;

	auto *txt = new TxtWidget(String("Press the left and right mouse buttons and see what happens"));
	txt->setOrientation(TxtWidget::LU);
	ow->AppendGameWidget(txt);

	auto *quad1 = new DrawQuadrangle();
	quad1->SetMouseButton(VK_LBUTTON);
	quad1->SetColors(BLUE, RED);
	quad1->SetRadius(5, 3);
	quad1->SetDepth(2);
	quad1->EnableDrawCircles(true);
	ow->AppendGameWidget(quad1);

	auto *meas = new DrawMeasurer;
	meas->SetMouseButton(VK_RBUTTON);
	ow->AppendGameWidget(meas);

	layout->AppendGameWidget(ow);

	this->AppendGameWidget(layout);
}

void MethodsHome2::End()
{

}

void MethodsHome2::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void MethodsHome2::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
