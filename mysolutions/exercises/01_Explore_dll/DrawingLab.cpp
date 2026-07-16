#include "DrawingLab.h"

#include <TxtWidget.h>
#include <SpaceWidget.h>

#include "House.h"
#include "BelgianFlag.h"
#include "GameBoard.h"

#include "ColumnChart.h"
#include "ColorChart.h"
#include "TrafficLight.h"
#include "Dice.h"
#include "AlphaDemonstration.h"

DrawingLab::DrawingLab()
{
}

DrawingLab::~DrawingLab()
{
}

#define WIDTH  800
#define HEIGHT 600

void DrawingLab::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("DrawingLab - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void DrawingLab::Start()
{
	unsigned border = 5;
	unsigned innerborder = 10;
	COLOR bg{ FULLYTRANSPARENT };

	GameWidgetLayout *layout1 = new VGameWidgetLayout;
	layout1->SetOuterBounds(POINT{ WIDTH / 12, 0 }, POINT{ WIDTH / 4, HEIGHT });
	layout1->SetBorder(border);
	layout1->SetInnerBorder(innerborder);

	auto txt = new TxtWidget(String("Maarten"));
	txt->setOrientation(TxtWidget::LU);
	layout1->AppendGameWidget(txt->SetBackground(bg)->SetBorder(0));
	m_all[0] = txt;

	auto txt2 = new TxtWidget(String("One\nTwo\nThree"));
	txt2->setOrientation(TxtWidget::LU);
	layout1->AppendGameWidget(txt2->SetBackground(bg)->SetBorder(0));
	m_all[1] = txt2;

	layout1->AppendGameWidget((m_all[2] = new House)->SetBackground(bg)->SetBorder(0));
	layout1->AppendGameWidget((m_all[3] = new BelgianFlag)->SetBackground(bg)->SetBorder(0));
	layout1->AppendGameWidget((m_all[4] = new GameBoard)->SetBackground(bg)->SetBorder(0));

	this->AppendGameWidget(layout1);
	
#if 1
	GameWidgetLayout *layout2 = new VGameWidgetLayout;
	layout2->SetOuterBounds(POINT{ WIDTH / 2 + WIDTH / 12, 0 }, POINT{ WIDTH / 4, HEIGHT });
	layout2->SetBorder(border);

	layout2->SetInnerBorder(innerborder);

	layout2->AppendGameWidget((m_all[5] = new ColumnChart)->SetBackground(bg)->SetBorder(0));
	layout2->AppendGameWidget((m_all[6] = new ColorChart)->SetBackground(bg)->SetBorder(0));

	GameWidgetLayout *layout3 = new HGameWidgetLayout;
	layout3->SetBorder(0);
	layout3->SetInnerBorder(10);
	layout3->AppendGameWidget((m_all[7] = new TrafficLight(true, true, true))->SetBackground(bg)->SetBorder(0));
	layout3->AppendGameWidget((new TrafficLight(false, false, true))->SetBackground(bg)->SetBorder(0));
	auto spacer = new SpaceWidget(20, 0, false, false);
	layout3->AppendGameWidget(spacer);

	layout3->AppendGameWidget((m_all[8] = new Dice)->SetBackground(bg)->SetBorder(0));

	layout2->AppendGameWidget(layout3);

	layout2->AppendGameWidget((m_all[9] = new AlphaDemonstration)->SetBackground(bg)->SetBorder(0));
	this->AppendGameWidget(layout2);
#endif
}

void DrawingLab::End()
{

}

void DrawingLab::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
}

void DrawingLab::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
	ge->DrawSolidBackground(COLOR{ 238, 232, 170 });
}

void DrawingLab::PostDraw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
	ge->SetColor(BLACK);

	for (unsigned i = 0; i < m_all.size(); ++i)
	{
		RECT r = m_all[i]->GetOuterBounds();
		String label = String(1 + i) + String(". ");
		POINT lSize = label.DrawSize();
		ge->DrawString(label, r.left - lSize.x - 10, r.top);
	}
}
