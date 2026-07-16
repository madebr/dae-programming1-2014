#include "MaxTextBox.h"


MaxTextBox::MaxTextBox(unsigned nb) : m_txt(), m_btn()
{
	for (unsigned i = 0; i < nb; ++i)
	{
		auto e = new LimitedTextBox(LTBValType::LIMITINTEGER);
		m_txt.push_back(e);
	}
}

MaxTextBox::~MaxTextBox()
{
	for (auto e : m_txt)
		delete e;
}

void MaxTextBox::ApplyBounds()
{
	auto tip = GetSizingTip();
	auto width = GetInnerBoundsWidth();
	auto w = (width - m_txt.size() * tip.spacing) / (m_txt.size() + 1);
	auto x = innerbounds.left;
	auto dx = w + tip.spacing;
	auto h = GetInnerBoundsHeight();
	for (auto e : m_txt)
	{
		e->SetBounds(x, innerbounds.top, w, h);
		x += dx;
		e->SetText(String(GetRandomNumber(0, 30)));
	}
	m_btn.SetBounds(x, innerbounds.top, w, h);
	m_btn.SetText(String("Max"));

}

int MaxTextBox::GetRandomNumber(int min, int max)
{
	return min + (rand() % (max - min));
}

TextBox *MaxTextBox::GetMax(TextBox *first, TextBox *second)
{
	auto v1 = first->GetText().ToInteger();
	auto v2 = second->GetText().ToInteger();
	if (v1 >= v2)
		return first;
	else
		return second;
}

void MaxTextBox::Tick(double deltaTime)
{
	if (m_btn.IsPressed() && this->m_txt.size())
	{
		for (auto e : m_txt)
			e->SetDefaultBackColor();
		TextBox *max = m_txt[0];
		for (unsigned i = 1; i < m_txt.size(); ++i)
		{
			max = GetMax(max, m_txt[i]);
		}
		max->SetBackColor(GREEN);
	}
}

void MaxTextBox::Draw(RECT r)
{
}

POINT MaxTextBox::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	auto nb = 1 + m_txt.size();

	res.x += 50 * nb + m_txt.size() * tip.spacing;

	res.y += tip.txtHeight;
	return res;
}

POINT MaxTextBox::Resizable()
{
	return POINT{ 0, 0 };
}
