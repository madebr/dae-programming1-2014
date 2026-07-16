#include "DrawMeasurer.h"

DrawMeasurer::DrawMeasurer() :
m_button(VK_LBUTTON),
m_c(BLACK), m_r(5),
m_pi(0),
m_l(0)
{
	for (auto &p : m_p)
	{
		p.x = 0;
		p.y = 0;
	}
}

DrawMeasurer::~DrawMeasurer()
{
}

void DrawMeasurer::SetMouseButton(unsigned button)
{
	m_button = button;
}
void DrawMeasurer::ApplyBounds()
{

}

#define DIST(P1, P2) sqrt(((P1).x - (P2).x)*((P1).x - (P2).x) + ((P1).y - (P2).y)*((P1).y - (P2).y))

void DrawMeasurer::Tick(double deltaTime)
{
	if (m_button)
	{
		auto *const ge = GameEngine::GetSingleton();
		if (ge->IsMouseButtonPressed(m_button))
		{
			m_p[m_pi++] = ge->GetMousePosition();
			m_pi %= m_p.size();
			m_l = static_cast<unsigned>(DIST(m_p[0], m_p[1]));
		}
	}
}

#define CENTER(P1, P2) POINT{((P1).x + (P2).x) / 2, ((P1).y + (P2).y) / 2}

void DrawMeasurer::Draw(RECT)
{
	auto *const ge = GameEngine::GetSingleton();
	ge->SetColor(m_c);
	ge->DrawLine(m_p[0], m_p[1]);
	ge->FillEllipse(m_p[0], m_r, m_r);
	ge->FillEllipse(m_p[1], m_r, m_r);
	String sl(m_l);
	POINT sls = sl.DrawSize();
	POINT cl = CENTER(m_p[0], m_p[1]);
	POINT psl{ cl.x - sls.x / 2, cl.y - sls.y / 2 };
	ge->DrawString(sl, psl.x, psl.y);

}

POINT DrawMeasurer::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += 0;
	res.x = std::max(res.x, sizehint.x);

	res.y += 0;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
