#include "DrawThreeTriangles.h"


DrawThreeTriangles::DrawThreeTriangles(unsigned radius) : 
	m_radius(radius)
{
}

DrawThreeTriangles::~DrawThreeTriangles()
{
}

void DrawThreeTriangles::ApplyBounds()
{

}

void DrawThreeTriangles::Tick(double deltaTime)
{

}

void DrawThreeTriangles::DrawTriangle(POINT c, unsigned angle)
{
	double a = angle * M_PI / 180;
	double a2 = a + M_PI / 3;
	POINT p2{ static_cast<LONG>(c.x + m_radius * cos(a)) , static_cast<LONG>(c.y - m_radius * sin(a))  };
	POINT p3{ static_cast<LONG>(c.x + m_radius * cos(a2)), static_cast<LONG>(c.y - m_radius * sin(a2)) };
	auto *const ge = GameEngine::GetSingleton();
	ge->DrawLine(c, p2);
	ge->DrawLine(c, p3);
	ge->DrawLine(p2, p3);
}

void DrawThreeTriangles::Draw(RECT)
{
	POINT c = GetCenter();
	unsigned height = GetInnerBoundsHeight();
	for (unsigned i = 0; i < 3; ++i)
		DrawTriangle(c, 120 * i);
}

POINT DrawThreeTriangles::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += 2 * m_radius;

	res.y += 2 * m_radius;
	return res;
}

POINT DrawThreeTriangles::Resizable()
{
	return POINT{ 0, 0 };
}
