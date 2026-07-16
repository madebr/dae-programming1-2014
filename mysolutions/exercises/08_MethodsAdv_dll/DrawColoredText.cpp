#include "DrawColoredText.h"

#include "MaxTextBox.h"


DrawColoredText::DrawColoredText(String text, COLOR color, float fontSize) :
m_text(text), m_color(color), m_fnt(String("Helvetica Narrow"), fontSize)
{
}

#define DEFAULTWIDTH 75

DrawColoredText::~DrawColoredText()
{
}

void DrawColoredText::ApplyBounds()
{
}

void DrawColoredText::Tick(double deltaTime)
{
}

void DrawColoredText::_DrawColoredText(const String &textRef, const COLOR &colorRef, int x, int y)
{
	auto *const ge = GameEngine::GetSingleton();
	ge->SetFont(&m_fnt);
	ge->SetColor(colorRef);
	ge->DrawString(textRef, x, y);
	ge->SetDefaultFont();
}

void DrawColoredText::Draw(RECT r)
{
	_DrawColoredText(m_text, m_color, innerbounds.left, innerbounds.top);
}

POINT DrawColoredText::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	auto maxText = m_text.DrawSize(&m_fnt);
	res.x += maxText.x;

	res.y += maxText.y;
	return res;
}

POINT DrawColoredText::Resizable()
{
	return POINT{ 0, 0 };
}