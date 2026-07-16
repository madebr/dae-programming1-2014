#include "ButtonWidget.h"


ButtonWidget::ButtonWidget(String text, POINT size) : GameWidget(), m_button(), m_text(text), m_size(size)
{
}


ButtonWidget::~ButtonWidget()
{
}

Button &ButtonWidget::GetButton()
{
	return m_button;
}

void ButtonWidget::ApplyBounds()
{
	m_button.SetBounds(innerbounds.left, innerbounds.top, GetInnerBoundsWidth(), GetInnerBoundsHeight());
	m_button.SetText(m_text);
}

void ButtonWidget::Tick(double deltaTime)
{
}

void ButtonWidget::Draw(RECT r)
{
}

POINT ButtonWidget::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	if (m_size.x <= 0)
		res.x = std::max(res.x, sizehint.x);
	else
		res.x += m_size.x;

	if (m_size.y <= 0)
		res.y = std::max(res.y, sizehint.y);
	else
		res.y += m_size.y;

	return res;
}

POINT ButtonWidget::Resizable()
{
	return POINT{ m_size.x < 0, m_size.y < 0 };
}
