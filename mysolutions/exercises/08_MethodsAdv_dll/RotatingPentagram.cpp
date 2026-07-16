#include "RotatingPentagram.h"


RotatingPentagram::RotatingPentagram(unsigned nb, float radius, float omega, COLOR color) :
m_nb(nb), m_radius(radius), m_color(color), m_omega(omega), m_angle(0)
{
}

RotatingPentagram::~RotatingPentagram()
{
}

void RotatingPentagram::ApplyBounds()
{

}

void RotatingPentagram::Tick(double deltaTime)
{
	m_angle += m_omega * static_cast<float>(deltaTime);
}

void RotatingPentagram::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	ge->SetColor(m_color);
	PaintXgram(m_nb, m_angle);
}

POINT RotatingPentagram::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += 0;
	res.x = std::max(res.x, sizehint.x);

	res.y += 0;
	res.y = std::max(res.y, sizehint.y);
	return res;
}



void RotatingPentagram::PaintXgram(unsigned nb, float angle) const
{
	double increaser;

	if (m_nb == 6) {
		this->PaintXgram(nb / 2, angle);
		this->PaintXgram(nb / 2, static_cast<float>(angle + M_PI));
		return;
	}
	if (nb & 1)
		increaser = (nb / 2) * 2 * M_PI / nb;
	else
		if ((nb / 2) & 0x1) {
			increaser = (nb / 2 - 2) * 2 * M_PI / nb;
		}
		else
			increaser = (nb / 2 - 1) * 2 * M_PI / nb;

	double p1angle1 = angle;
	DOUBLE2 center{ static_cast<double>(innerbounds.left + innerbounds.right) / 2 ,
		static_cast<double>(innerbounds.top + innerbounds.bottom) / 2};
	DOUBLE2 p1 = center + m_radius * DOUBLE2(cos(p1angle1), sin(p1angle1)), p2;
	for (unsigned i = 1; i <= nb; ++i) {
		double p2Angle = angle + increaser * i;
		p2 = center + m_radius * DOUBLE2(cos(p2Angle), sin(p2Angle));
		GameEngine::GetSingleton()->DrawLine(p1, p2);
		p1 = p2;
	}
}
