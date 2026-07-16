#include "SavingsAccount.h"


SavingsAccount::SavingsAccount(int initial, int interest, int years) : 
	m_initial(initial), m_interest(interest), m_years(years)
{
}

SavingsAccount::~SavingsAccount()
{
}

#define COLUMN 60

void SavingsAccount::ApplyBounds()
{

}

void SavingsAccount::Tick(double deltaTime)
{
}

void SavingsAccount::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	int x = innerbounds.left, y = innerbounds.top;
	int dx = COLUMN, dy = tip.fontSize;

	ge->DrawString(String("Savings account"), x, y);
	
	float savings = static_cast<float>(m_initial);
	for (unsigned year = 1; year < m_years + 1; year++)
	{
		y += dy;
		savings *= static_cast<float>(1 + 0.01 * m_interest);
		ge->DrawString(String(year), x, y);
		ge->DrawString(String(savings, 1), x + dx, y);
	}
}

POINT SavingsAccount::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += (m_years + 1) * tip.txtHeight;
	res.x = std::max(res.x, sizehint.x);

	res.y += 2 * COLUMN;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
