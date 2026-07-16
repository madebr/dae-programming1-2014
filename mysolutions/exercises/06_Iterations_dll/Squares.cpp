#include "Squares.h"

#define MAXNB 12

Square::Square(unsigned nb) : m_c1{ 0, 0, 0, 0 }, m_c2{ 0, 0, 0, 0 }, m_border(true)
{
	initSize();
	setNb(nb);
}

Square::Square(unsigned nb, COLOR c1, COLOR c2) :
	m_c1(c1), m_c2(c2), m_border(false)
{
	initSize();
	setNb(nb);
}

void Square::setNb(unsigned nb)
{
	m_nb = nb;
}

void Square::initSize()
{
	m_smallest = 16;
	m_step = 8;
}

Square::~Square()
{
}

void Square::ApplyBounds()
{

}

void Square::Tick(double deltaTime)
{

}

void Square::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	int cx = innerbounds.left + (innerbounds.right - innerbounds.left) / 2;
	int cy = innerbounds.top + (innerbounds.bottom - innerbounds.top) / 2;

	const int rect_width_2 = m_smallest / 2 + (m_nb - 1) * m_step;

	RECT dr{
		cx - rect_width_2,
		cy - rect_width_2,
		cx + rect_width_2,
		cy + rect_width_2 };
	
	COLOR active = (m_nb % 2) ? m_c1 : m_c2;
	COLOR next = (m_nb % 2) ? m_c2 : m_c1;
	COLOR original = ge->GetColor();

	for (unsigned i = 0; i < m_nb; ++i) {
		ge->SetColor(active);
		ge->FillRect(dr);

		COLOR tmp = active;
		active = next;
		next = tmp;

		if (m_border)
		{
			ge->SetColor(COLOR{ 0, 0, 0 });
			ge->DrawRect(dr);
		}
		dr.left += m_step;
		dr.top += m_step;
		dr.right -= m_step;
		dr.bottom -= m_step;
	}
	ge->SetColor(original);
}

POINT Square::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	int width = m_smallest + 2 * MAXNB * m_step;

	res.x += width;
	res.x = std::max(res.x, sizehint.x);

	res.y += width;
	res.y = std::max(res.y, sizehint.y);
	return res;
}

#include "TxtWidget.h"
#include "InputWidget.h"

Squares::Squares(unsigned init) : VGameWidgetLayout()
{
	auto *input = new InputWidget(25);
	input->add_input(String("Number of squares"), LTBValType::LIMITINTEGER, String(init), String(), -1, false);
	m_input = input->getLTB(0);
	this->AppendGameWidget(input);
	this->AppendGameWidget(m_square1 = new Square(init));
	this->AppendGameWidget(m_square2 = new Square(init, COLOR{ 0, 0, 255 }, COLOR{ 0, 255, 0 }));
}
void Squares::DoTick(double deltaTime)
{
	if (m_input->IsEntered())
	{
		size_t steps = m_input->GetText().ToInteger();
		if ((steps < 2) || (steps > MAXNB))
			m_input->SetBackColor(COLOR(255, 0, 0));
		else
		{
			m_input->SetDefaultBackColor();
			m_square1->setNb(steps);
			m_square2->setNb(steps);
		}
	}
	HVBaseGameWidgetLayout::DoTick(deltaTime);
}
