#include "DrawTriangleNumber.h"

#include "MaxTextBox.h"


DrawTriangleNumber::DrawTriangleNumber(unsigned min, unsigned max, unsigned char radius) :
m_min(min), m_max(max), m_nb(MaxTextBox::GetRandomNumber(min, max)), m_radius(radius)
{
}

#define DEFAULTWIDTH 75

DrawTriangleNumber::~DrawTriangleNumber()
{
}

void DrawTriangleNumber::ApplyBounds()
{
	auto tip = GetSizingTip();
	m_btn.SetBounds(innerbounds.left, innerbounds.top, DEFAULTWIDTH, tip.txtHeight);
	m_btn.SetText(String("TRIANGLE"));
}

void DrawTriangleNumber::Tick(double deltaTime)
{
	if (m_btn.IsPressed())
		m_nb = MaxTextBox::GetRandomNumber(m_min, m_max);
}

void DrawTriangleNumber::_DrawTriangleNumber(unsigned nr, unsigned x, unsigned y)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	auto spacing = tip.fontSize * 2;
	for (unsigned xn = 0; xn < nr; xn++)
	{
		ge->FillEllipse(x, y, m_radius, m_radius);
		x += spacing;
	}
	ge->DrawString(String(nr), x, y);
}

void DrawTriangleNumber::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	ge->SetColor(BLACK);
	auto tip = GetSizingTip();
	auto spacing = tip.fontSize * 2;
	auto _x0 = innerbounds.left + DEFAULTWIDTH + tip.spacing + m_radius / 2;
	auto _y0 = innerbounds.top + m_radius / 2;
	for (unsigned yn = m_nb, x0 = _x0, x = x0, y0 = _y0;
		yn > 0;
		yn--, x0 += spacing / 2, x = x0, y0 += spacing)
	{
#if 1
		_DrawTriangleNumber(yn, x0, y0);
#else
		for (unsigned xn = 0; xn < yn; xn++)
		{
			ge->FillEllipse(x, y0, m_radius, m_radius);
			x += spacing;
		}
		ge->DrawString(String(yn), x, y0);
#endif
	}
}

POINT DrawTriangleNumber::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();
	auto spacing = tip.fontSize* 2;

	auto maxText = String(m_max).DrawSize();
	res.x += DEFAULTWIDTH + tip.spacing +  (m_max - 1) * spacing + m_radius + tip.spacing + maxText.x;

	res.y += std::max(static_cast<unsigned>(tip.txtHeight), static_cast<unsigned>((m_max - 1) * spacing + m_radius + tip.spacing + maxText.y));
	return res;
}

POINT DrawTriangleNumber::Resizable()
{
	return POINT{ 0, 0 };
}
