#include "DrawTriangles.h"


DrawTriangles::DrawTriangles(unsigned width, unsigned height, unsigned nr) :
m_width(width), m_height(height), m_nr(nr)
{
}

DrawTriangles::~DrawTriangles()
{
}

void DrawTriangles::ApplyBounds()
{

}

void DrawTriangles::Tick(double deltaTime)
{

}

void DrawTriangles::DrawTriangle(unsigned x, unsigned y, unsigned width, unsigned height)
{
	auto *const ge = GameEngine::GetSingleton();
	POINT p1{ static_cast<LONG>(x), static_cast<LONG>(y) };
	POINT p2{ static_cast<LONG>(x + width), static_cast<LONG>(y) };
	POINT p3{ (p1.x + p2.x) / 2, static_cast<LONG>(y - height) };
	ge->DrawLine(p1, p2);
	ge->DrawLine(p1, p3);
	ge->DrawLine(p2, p3);
}

void DrawTriangles::Draw(RECT)
{
	unsigned dx = GetInnerBoundsWidth() / m_nr;
	unsigned height = GetInnerBoundsHeight();
	for (unsigned i = 0, x = innerbounds.left; i < m_nr; ++i, x += dx)
		DrawTriangle(x, innerbounds.bottom, dx, height);
}

POINT DrawTriangles::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += m_width;

	res.y += m_height;
	return res;
}

POINT DrawTriangles::Resizable()
{
	return POINT{ 0, 0 };
}
