#include "SelectionsHome2.h"

#include "GameEngine.h"

#include "Bomb.h"

SelectionsHome2::SelectionsHome2()
{
}

SelectionsHome2::~SelectionsHome2()
{
}


void SelectionsHome2::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("SelectionsHome2 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(1600);
	gameSettings.SetWindowHeight(800);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void SelectionsHome2::Start()
{
	auto *const ge = GameEngine::GetSingleton();
	COLOR bg{ 200, 200, 200 };
	int border = 5;

	GameWidgetLayout *flayout = new HGameWidgetLayout;

	for (int i = 0; i < 4; ++i)
	{
		GameWidgetLayout *layout = new VGameWidgetLayout;
		layout->SetInnerBorder(border);
		for (int j = 0; j < 2; ++j)
		{
			auto b = new Bomb(this);
			m_bombs.push_back(b);
			layout->AppendGameWidget(b->SetBackground(bg)->SetBorder(border));
		}
		flayout->AppendGameWidget(layout);
	}

	flayout->SetOuterBounds(POINT{ 0, 0 }, POINT{ ge->GetWidth(), ge->GetHeight() });
	flayout->SetBorder(border);
	flayout->SetInnerBorder(border);

	this->AppendGameWidget(flayout);
}

void SelectionsHome2::End()
{
}


void SelectionsHome2::Tick(double deltaTime)
{
}

void SelectionsHome2::Detonate()
{
	for (auto b : m_bombs)
		b->Detonate();
}

void SelectionsHome2::Draw(RECT rect)
{
}
