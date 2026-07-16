#include "SelectionsAdd1.h"

#include "GameEngine.h"

#include "DiceThrow.h"

#include "GameWidgetContainer.h"
#include "FpsWidget.h"

SelectionsAdd1::SelectionsAdd1()
{
}


SelectionsAdd1::~SelectionsAdd1()
{
}

#define WIDTH 1700
#define HEIGHT 900

void SelectionsAdd1::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);

	gameSettings.SetWindowTitle(String("SelectionsAdd1 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void SelectionsAdd1::Start()
{
	int border = 5;
	COLOR bg{ 200, 200, 200 };

	std::shared_ptr<DiceThrow::Dices> dices(new DiceThrow::Dices);

	GameWidgetLayout *layout1 = (new VGameWidgetLayout)->SetInnerBorder(border);
	layout1->SetBorder(0);
	layout1->AppendGameWidget((new DiceThrow(dices, 1))->SetBackground(bg)->SetBorder(border));
	layout1->AppendGameWidget((new DiceThrow(dices, 2))->SetBackground(bg)->SetBorder(border));
	layout1->AppendGameWidget((new DiceThrow(dices, 3))->SetBackground(bg)->SetBorder(border));
	layout1->AppendGameWidget((new FpsWidget())->EnableDrawBounds());

	GameWidgetLayout *layout1b = (new VGameWidgetLayout)->SetInnerBorder(border);
	layout1b->SetBorder(0);
	layout1b->AppendGameWidget((new DiceThrow(dices, 4))->SetBackground(bg)->SetBorder(border));
	layout1b->AppendGameWidget((new DiceThrow(dices, 5))->SetBackground(bg)->SetBorder(border));

	GameWidgetLayout *lTotal = (new HGameWidgetLayout)->SetInnerBorder(border);
	lTotal->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	lTotal->SetBorder(border);

	lTotal->AppendGameWidget(layout1);
	lTotal->AppendGameWidget(layout1b);
	lTotal->AppendGameWidget((new DiceThrow(dices, 6))->SetBackground(bg)->SetBorder(border));
	lTotal->AppendGameWidget((new DiceThrow(dices, 7))->SetBackground(bg)->SetBorder(border));

	this->AppendGameWidget(lTotal);
}

void SelectionsAdd1::End()
{

}

void SelectionsAdd1::Tick(double deltaTime)
{

}

void SelectionsAdd1::Draw(RECT rect)
{

}
