#include "StretchWidget.h"


StretchWidget::StretchWidget()
{
}

StretchWidget::~StretchWidget()
{
}

void StretchWidget::ApplyBounds()
{

}

void StretchWidget::Tick(double deltaTime)
{

}

void StretchWidget::Draw(RECT r)
{
}

POINT StretchWidget::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x = std::max(res.x, sizehint.x);

	res.y = std::max(res.y, sizehint.y);
	return res;
}

POINT StretchWidget::Resizable()
{
	return POINT{ 1, 1 };
}
