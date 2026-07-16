#include "Stairs.h"

#define MAXNB 12
#define STEP 16

Stair::Stair(size_t steps, COLOR c1, COLOR c2) : m_steps(steps), m_c1(c1), m_c2(c2)
{
}

Stair::~Stair()
{
}

void Stair::set_steps(size_t nb)
{
	m_steps = nb;
}

void Stair::ApplyBounds()
{
}

void Stair::Tick(double deltaTime)
{
}

void Stair::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	int dim = m_steps * STEP;
	int x = innerbounds.left + (GetInnerBoundsWidth() - dim) / 2;
	int y = innerbounds.top + (GetInnerBoundsHeight() - dim) / 2;

	COLOR current(m_c1), next(m_c2);
	COLOR original = ge->GetColor();
	for (unsigned i = 0; i < m_steps; ++i)
	{
		ge->SetColor(current);
		ge->DrawLine(x, y, x + STEP, y);
		ge->DrawLine(x + STEP, y, x + STEP, y + STEP);
		x += STEP;
		y += STEP;
		COLOR tmp = next;
		next = current;
		current = tmp;
	}
	ge->SetColor(original);
}

POINT Stair::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	int dim = MAXNB * STEP;

	res.x += dim;
	res.x = std::max(res.x, sizehint.x);

	res.y += dim;
	res.y = std::max(res.y, sizehint.y);
	return res;
}

Pyramid::Pyramid(size_t steps, COLOR c1, COLOR c2) : m_steps(steps), m_c1(c1), m_c2(c2)
{
}

Pyramid::~Pyramid()
{
}

void Pyramid::set_steps(size_t nb)
{
	m_steps = nb;
}

void Pyramid::ApplyBounds()
{
}

void Pyramid::Tick(double deltaTime)
{
}

void Pyramid::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	int x = innerbounds.left + (GetInnerBoundsWidth() - STEP) / 2;
	int y = innerbounds.top + (GetInnerBoundsHeight() - m_steps * STEP) / 2;

	COLOR current(m_c1), next(m_c2);
	COLOR original = ge->GetColor();
	for (unsigned i = 0; i < m_steps; ++i)
	{
		ge->SetColor(current);
		ge->FillRect(x, y, x + (i + 1) * STEP, y + STEP);
		x -= STEP / 2;
		y += STEP;
		COLOR tmp = next;
		next = current;
		current = tmp;
	}
	ge->SetColor(original);
}

POINT Pyramid::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	int dim = MAXNB * STEP;

	res.x += dim;
	res.x = std::max(res.x, sizehint.x);

	res.y += dim;
	res.y = std::max(res.y, sizehint.y);
	return res;
}


#include "InputWidget.h"

Stairs::Stairs(unsigned init) : VGameWidgetLayout(), m_input(nullptr), m_stair(nullptr), m_pyramid(nullptr)
{
	auto *input = new InputWidget(25);
	input->add_input(String("Number of steps"), LTBValType::LIMITINTEGER, String(init), String(), -1, false);
	m_input = input->getLTB(0);
	this->AppendGameWidget(input);
	this->AppendGameWidget(m_stair = new Stair(init, COLOR(255, 0, 0), COLOR(0, 0, 255)));
	this->AppendGameWidget(m_pyramid = new Pyramid(init, COLOR(0, 255, 0), COLOR(255, 0, 0)));
}

void Stairs::DoTick(double deltaTime)
{
	if (m_input->IsEntered())
	{
		int steps = m_input->GetText().ToInteger();
		if ((steps < 2) || (steps > MAXNB))
			m_input->SetBackColor(COLOR(255, 0, 0));
		else
		{
			m_input->SetDefaultBackColor();
			m_stair->set_steps(steps);
			m_pyramid->set_steps(steps);
		}
	}
	HVBaseGameWidgetLayout::DoTick(deltaTime);
}
