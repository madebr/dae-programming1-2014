#include "MethodsAdvLab1.h"

#include <StretchWidget.h>

#include "MaxTextBox.h"
#include "DebugMaxTextBox.h"
#include "DrawTriangleNumber.h"
#include "DrawColoredText.h"

MethodsAdvLab1::MethodsAdvLab1()
{
}

MethodsAdvLab1::~MethodsAdvLab1()
{
}

#define WIDTH  592
#define HEIGHT 417

void MethodsAdvLab1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsAdvLab1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsAdvLab1::Start()
{
	COLOR bg{ WHITE };
	auto border = 10;

	GameWidgetLayout *layout = new VGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(border);

	layout->SetInnerBorder(border);

	layout->AppendGameWidget(new MaxTextBox(5));
	{
		GameWidgetLayout *layout1 = new HGameWidgetLayout;
		layout1->SetInnerBorder(border);
		{
			auto layout2 = new VGameWidgetLayout();
			layout2->SetInnerBorder(border);
			{
				layout2->AppendGameWidget(new DebugMaxTextBox());
				layout2->AppendGameWidget(new StretchWidget());
				layout2->AppendGameWidget(new DrawColoredText(String("HOWEST"), RED));
				layout2->AppendGameWidget(new DrawColoredText(String("DAE"), BLUE));
			}
			layout1->AppendGameWidget(layout2);
		}

		layout1->AppendGameWidget(new DrawTriangleNumber());

		layout->AppendGameWidget(layout1);
	}

	this->AppendGameWidget(layout);
}

void MethodsAdvLab1::End()
{

}

void MethodsAdvLab1::Tick(double deltaTime)
{
}

void MethodsAdvLab1::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
