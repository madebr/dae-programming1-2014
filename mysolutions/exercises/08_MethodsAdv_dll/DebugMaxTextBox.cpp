#include "DebugMaxTextBox.h"

#include "MaxTextBox.h"


DebugMaxTextBox::DebugMaxTextBox() : m_txt(), m_btn()
{
	for (auto &e : m_txt)
		e = new TextBox();
}

DebugMaxTextBox::~DebugMaxTextBox()
{
	for (auto e : m_txt)
		delete e;
}

void DebugMaxTextBox::ApplyBounds()
{
	auto tip = GetSizingTip();
	auto width = GetInnerBoundsWidth();
	auto w = (width - tip.spacing) / 2;
	auto x = innerbounds.left;
	auto dx = w + tip.spacing;
	auto h = (GetInnerBoundsHeight() - tip.spacing) / 2;
	auto dy = h + tip.spacing;
	m_txt[0]->SetBounds(x, innerbounds.top, w, h);
	m_txt[1]->SetBounds(x + dx, innerbounds.top, w, h);
	m_txt[2]->SetBounds(x, innerbounds.top + dy, w, h);
	m_btn.SetBounds(x + dx, innerbounds.top + dy, w, h);
	m_txt[0]->SetText(String(MaxTextBox::GetRandomNumber(0, 40)));
	m_txt[1]->SetText(String(MaxTextBox::GetRandomNumber(0, 40)));
	m_txt[2]->SetEnabled(false);
	m_btn.SetBounds(x + dx, innerbounds.top + dy, w, h);
	m_btn.SetText(String("Draw"));

}

void DebugMaxTextBox::Tick(double deltaTime)
{
	if (m_btn.IsPressed() && this->m_txt.size())
	{
		m_txt[0]->SetDefaultBackColor();
		m_txt[1]->SetDefaultBackColor();
		auto max = MaxTextBox::GetMax(m_txt[0], m_txt[1]);
		max->SetBackColor(GREEN);
		m_txt[2]->SetText(max->GetText());
	}
}

void DebugMaxTextBox::Draw(RECT r)
{
}

POINT DebugMaxTextBox::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += 50 * 2 + tip.spacing;

	res.y += tip.txtHeight * 2 + tip.spacing;
	return res;
}

POINT DebugMaxTextBox::Resizable()
{
	return POINT{ 0, 0 };
}