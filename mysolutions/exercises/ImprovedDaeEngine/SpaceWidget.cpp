#include "SpaceWidget.h"


SpaceWidget::SpaceWidget(unsigned minx, unsigned miny, bool resx, bool resy) : m_minx(minx), m_miny(miny), m_resx(resx), m_resy(resy)
{
	SetBackground(FULLYTRANSPARENT);
}

SpaceWidget::~SpaceWidget()
{
}

void SpaceWidget::ApplyBounds()
{

}

void SpaceWidget::Tick(double deltaTime)
{

}

void SpaceWidget::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
}

POINT SpaceWidget::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += m_minx;
	res.x = std::max(static_cast<int>(res.x), 1);

	res.y += m_miny;
	res.y = std::max(static_cast<int>(res.y), 1);
	return res;
}

POINT SpaceWidget::Resizable()
{
	return POINT{ m_resx, m_resy };
}
