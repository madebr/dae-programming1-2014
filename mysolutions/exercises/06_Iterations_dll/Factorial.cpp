#include "Factorial.h"


Factorial::Factorial() : m_input(LTBValType::LIMITINTEGER, String(), String(), -1, false)
{
}

Factorial::~Factorial()
{
}

#define WIDTH 350
#define COLUMN1 90
#define COLUMN2 40

void Factorial::ApplyBounds()
{
	auto tip = GetSizingTip();
	m_input.SetBounds(innerbounds.left + COLUMN1, innerbounds.top, COLUMN2, tip.txtHeight);
}

void Factorial::Tick(double deltaTime)
{
	if (m_input.IsEntered())
	{
		int val = m_input.GetText().ToInteger();
		if (val > 0) {
			String res("\n=1");
			String cross("x");
			int fac = 1;
			for (int i = 2; i <= val; i++)
			{
				res += cross + String(i);
				fac *= i;
			}
			if (val > 13)
				res = String(" [overflow]") + res;

			m_result = String("is ") + String(fac) + res;
		}
		else
			m_result = String();
	}
}

void Factorial::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	ge->DrawString(String("Factorial of"), innerbounds.left, innerbounds.top + tip.spacing);
	ge->DrawString(m_result, innerbounds.left + COLUMN1 + COLUMN2 + tip.spacing, innerbounds.top + tip.spacing, innerbounds.right, innerbounds.bottom);
}

POINT Factorial::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += WIDTH;
	res.x = std::max(res.x, sizehint.x);

	res.y += std::max(tip.txtHeight, tip.spacing + 3 * tip.fontSize);
	res.y = std::max(res.y, sizehint.y);
	return res;
}
