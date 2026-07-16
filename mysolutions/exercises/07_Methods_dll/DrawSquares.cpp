#include "DrawSquares.h"


DrawSquares::DrawSquares(unsigned outerSize, unsigned nr) :
m_OuterSize(outerSize), m_nr(nr)
{
}

DrawSquares::~DrawSquares()
{
}

void DrawSquares::ApplyBounds()
{

}

void DrawSquares::Tick(double deltaTime)
{

}

void DrawSquares::Draw(RECT)
{
	auto *const ge = GameEngine::GetSingleton();

	const unsigned w = GetInnerBoundsWidth();

	unsigned dx = std::max(1u, w / (2 * m_nr));

	
	int cx = (innerbounds.left + innerbounds.right) / 2;
	RECT r = innerbounds;
	for (unsigned i = 0; (i < m_nr) && (r.left < cx); r.left += dx, r.right -= dx, r.top += dx, r.bottom -= dx)
		ge->DrawRect(r);
}

POINT DrawSquares::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += m_OuterSize;

	res.y += m_OuterSize;
	return res;
}

POINT DrawSquares::Resizable()
{
	return POINT{ 0, 0 };
}
