#include "DrawRadialGradient.h"

DrawRadialGradient::DrawRadialGradient(unsigned radius, COLOR c1, COLOR c2) :
m_radius(radius), m_c1(c1), m_c2(c2)
{
}

DrawRadialGradient::~DrawRadialGradient()
{
}

void DrawRadialGradient::ApplyBounds()
{

}

void DrawRadialGradient::Tick(double deltaTime)
{

}

#define DELTA_ATTR(C1, C2, attribute) (C2. attribute - C1. attribute)
#define DELTA_COLOR(C1, C2, WIDTH) {DELTA_ATTR(C1, C2, red) / static_cast<double>(WIDTH), \
				DELTA_ATTR(C1, C2, green) / static_cast<double>(WIDTH), \
				DELTA_ATTR(C1, C2, blue) / static_cast<double>(WIDTH), \
				DELTA_ATTR(C1, C2, alpha) / static_cast<double>(WIDTH)}

void DrawRadialGradient::Draw(RECT)
{
	double dc[4] = DELTA_COLOR(m_c1, m_c2, m_radius);

	auto *const ge = GameEngine::GetSingleton();

	POINT c = GetCenter();
	unsigned r = 1;
	for (double cumColor[4] = { static_cast<double>(m_c1.red), static_cast<double>(m_c1.green), static_cast<double>(m_c1.blue), static_cast<double>(m_c1.alpha) }; r < m_radius; ++r, cumColor[0] += dc[0], cumColor[1] += dc[1], cumColor[2] += dc[2], cumColor[3] += dc[3])
	{
		ge->SetColor(COLOR(static_cast<unsigned char>(cumColor[0]), static_cast<unsigned char>(cumColor[1]), static_cast<unsigned char>(cumColor[2]), static_cast<unsigned char>(cumColor[3])));
		ge->DrawEllipse(c.x, c.y, r, r);
	}
}

POINT DrawRadialGradient::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += 2 * m_radius;

	res.y += 2 * m_radius;
	return res;
}

POINT DrawRadialGradient::Resizable()
{
	return POINT{ 0, 0 };
}
