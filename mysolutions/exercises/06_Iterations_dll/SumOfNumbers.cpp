#include "SumOfNumbers.h"

#define INPUTWIDTH 130

SumOfNumbers::SumOfNumbers() :
InputWidget(INPUTWIDTH)
{
	add_input(String("From"), LTBValType::LIMITINTEGER, String(), String(), -1, false);
	add_input(String("Till"), LTBValType::LIMITINTEGER, String(), String(), -1, false);
	add_input(String("Sum"));
	getLTB(2)->SetEnabled(false);
}

SumOfNumbers::~SumOfNumbers()
{
}

void SumOfNumbers::Tick(double deltaTime)
{
	InputWidget::Tick(deltaTime);
	auto *const tb_from = getLTB(0), *const tb_till = getLTB(1);
	if (tb_from->IsEntered() || tb_till->IsEntered())
	{
		int from = tb_from->GetText().ToInteger();
		int till = tb_till->GetText().ToInteger();
		if (from < till)
		{
			int sum = till * (till + 1) / 2 - (from - 1) * from / 2;
			getLTB(2)->SetText(String(sum));
		}
	}
}
