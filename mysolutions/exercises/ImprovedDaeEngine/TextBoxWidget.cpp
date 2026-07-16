#include "TextBoxWidget.h"


TextBoxWidget::TextBoxWidget(String text, POINT size) : m_textbox(LTBTxtType::LIMITLENGTH, text), m_size(size)
{
}


TextBoxWidget::~TextBoxWidget()
{
}

LimitedTextBox &TextBoxWidget::GetTextBox()
{
	return m_textbox;
}

void TextBoxWidget::ApplyBounds()
{
	m_textbox.SetBounds(innerbounds.left, innerbounds.top, GetInnerBoundsWidth(), GetInnerBoundsHeight());
}

void TextBoxWidget::Tick(double deltaTime)
{
}

void TextBoxWidget::Draw(RECT r)
{
}

POINT TextBoxWidget::SizeHint(POINT sizehint)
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

POINT TextBoxWidget::Resizable()
{
	return POINT{ m_size.x < 0, m_size.y < 0 };
}
