#include "Spirals.h"

#define MAXNB 12
#define STEP 8

Spiral::Spiral(unsigned steps, bool border, COLOR c) : m_steps(steps), m_border(border), m_color(c)
{
}

Spiral::~Spiral()
{
}

void Spiral::set_steps(size_t nb)
{
	m_steps = nb;
}

void Spiral::ApplyBounds()
{
}

void Spiral::Tick(double deltaTime)
{
}

COLOR adaptColor(COLOR c)
{
	c.red = std::max(c.red, UINT8(c.red + 3));
	c.green = std::max(c.green, UINT8(c.green + 3));
	c.blue = std::max(c.blue, UINT8(c.blue + 3));
	return c;
}

void Spiral::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	int dim = m_steps * 2 * STEP;
	int x = innerbounds.left + GetInnerBoundsWidth() / 2;
	int y = innerbounds.top + GetInnerBoundsHeight() / 2;
	POINT p0{ x, y };

	COLOR c(m_color);
	COLOR original = ge->GetColor();

	int size = STEP;
	POINT p(p0);
	for (unsigned i = 0; i < m_steps; ++i)
	{
		std::vector<POINT> pnts;
		pnts.push_back(p);
		p.y += size; pnts.push_back(p);
		p.x += size; pnts.push_back(p);
		size += STEP;
		p.y -= size; pnts.push_back(p);
		p.x -= size; pnts.push_back(p);
		size += STEP;
		ge->SetColor(c);

		POINT pt{ pnts[1].x + STEP, pnts[1].y };
		ge->FillRect(pnts[0], pt);
		c = adaptColor(c);

		pt = POINT{ pnts[1].x, pnts[1].y - STEP };
		ge->FillRect(pt, pnts[2]);
		c = adaptColor(c);

		pt = POINT{ pnts[3].x - STEP, pnts[3].y };
		ge->FillRect(pt, pnts[2]);
		c = adaptColor(c);

		pt = POINT{ pnts[3].x, pnts[3].y + STEP };
		ge->FillRect(pnts[4], pt);
		c = adaptColor(c);

		if (m_border)
		{
			ge->SetColor(original);
			ge->DrawPolygon(pnts, pnts.size(), false);
		}
	}
	ge->SetColor(original);
}

POINT Spiral::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	int dim = 2 * MAXNB * STEP;

	res.x += dim;
	res.x = std::max(res.x, sizehint.x);

	res.y += dim;
	res.y = std::max(res.y, sizehint.y);
	return res;
}

#include "InputWidget.h"

Spirals::Spirals(unsigned init) : VGameWidgetLayout(), m_input(nullptr), m_spiral1(nullptr), m_spiral2(nullptr)
{
	auto *input = new InputWidget(25);
	input->add_input(String("Number of loops"), LTBValType::LIMITINTEGER, String(init), String(), -1, false);
	m_input = input->getLTB(0);
	this->AppendGameWidget(input);
	this->AppendGameWidget(m_spiral1 = new Spiral(init, true, COLOR(255, 255, 255, 0)));
	this->AppendGameWidget(m_spiral2 = new Spiral(init, false, COLOR(100, 0, 0, 255)));
}

void Spirals::DoTick(double deltaTime)
{
	if (m_input->IsEntered())
	{
		size_t steps = m_input->GetText().ToInteger();
		if ((steps < 2) || (steps > MAXNB))
			m_input->SetBackColor(COLOR(255, 0, 0));
		else
		{
			m_input->SetDefaultBackColor();
			m_spiral1->set_steps(steps);
			m_spiral2->set_steps(steps);
		}
	}
	HVBaseGameWidgetLayout::DoTick(deltaTime);
}
