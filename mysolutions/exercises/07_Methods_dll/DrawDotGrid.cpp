#include "DrawDotGrid.h"

DrawDotGrid::DrawDotGrid(unsigned cols, unsigned rows, unsigned gap, unsigned radius, COLOR c):
m_cols(cols), m_rows(rows), m_gap(gap), m_radius(radius), m_color(c)
{
}

DrawDotGrid::~DrawDotGrid()
{
}

void DrawDotGrid::ApplyBounds()
{

}

void DrawDotGrid::Tick(double deltaTime)
{
}

void DrawDotGrid::Draw(RECT)
{
	auto *const ge = GameEngine::GetSingleton();
	ge->SetColor(m_color);
	for (unsigned xi = 0, x = innerbounds.left + m_radius; xi < m_cols; xi++, x += m_gap)
		for (unsigned yi = 0, y = innerbounds.top + m_radius; yi < m_rows; yi++, y += m_gap)
			ge->FillEllipse(x, y, m_radius, m_radius);
}

POINT DrawDotGrid::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += 2 * m_radius + (m_gap) * std::max(int(m_cols) - 1, 0);
	
	res.y += 2 * m_radius + (m_gap) * std::max(int(m_rows) - 1, 0);

	return res;
}

POINT DrawDotGrid::Resizable()
{
	return POINT{ 0, 0 };
}
