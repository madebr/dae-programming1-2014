#include "ColorChart.h"


ColorChart::ColorChart() : m_colors(8)
{
	//m_colors.resize(8);
	m_colors[0] = BLACK;
	m_colors[1] = RED;
	m_colors[2] = GREEN;
	m_colors[3] = BLUE;
	m_colors[4] = YELLOW;
	m_colors[5] = MAGENTA;
	m_colors[6] = CYAN;
	m_colors[7] = WHITE;
}

ColorChart::~ColorChart()
{
}

void ColorChart::ApplyBounds()
{

}

void ColorChart::Tick(double deltaTime)
{

}

#define ITEMWIDTH 35

void ColorChart::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();



	auto it = m_colors.begin();
	for (unsigned i = 0, x = innerbounds.left, xn = x + ITEMWIDTH; i < m_colors.size(); ++i, ++it, x = xn, xn += ITEMWIDTH)
	{
		ge->SetColor(*it);
		ge->FillRect(POINT{ static_cast<LONG>(x), innerbounds.top }, POINT{ static_cast<LONG>(xn), innerbounds.bottom });
	}
	ge->SetColor(BLACK);
	ge->DrawRect(innerbounds);
}

POINT ColorChart::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += ITEMWIDTH * m_colors.size();

	res.y += ITEMWIDTH;
	return res;
}
 

POINT ColorChart::Resizable()
{
	return POINT{0, 0};
}