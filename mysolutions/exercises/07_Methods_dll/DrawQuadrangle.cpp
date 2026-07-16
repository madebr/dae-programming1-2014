#include "DrawQuadrangle.h"

DrawQuadrangle::DrawQuadrangle(bool maximized) :
m_button(0), m_depth(1), m_drawCircles(false),
m_c1(BLACK), m_c2(BLACK), m_r1(0), m_r2(0),
m_pi(0)
{
	m_p[0].x = maximized;
}

DrawQuadrangle::~DrawQuadrangle()
{
}

void DrawQuadrangle::SetMouseButton(unsigned button)
{
	m_button = button;
}

void DrawQuadrangle::SetColors(COLOR c1, COLOR c2)
{
	m_c1 = c1;
	m_c2 = c2;
}

void DrawQuadrangle::SetRadius(unsigned r1, unsigned r2)
{
	m_r1 = r1;
	m_r2 = r2;
}

void DrawQuadrangle::EnableDrawCircles(bool enable)
{
	m_drawCircles = enable;
}

void DrawQuadrangle::SetDepth(unsigned depth)
{
	m_depth = depth;
}

void DrawQuadrangle::ApplyBounds()
{
	if (m_p[0].x)
		SetPointsToMax();
	else
		for (auto &p : m_p)
		{
			p.x = 0;
			p.y = 0;
		}
}

void DrawQuadrangle::Tick(double deltaTime)
{
	if (m_button)
	{
		auto *const ge = GameEngine::GetSingleton();
		if (ge->IsMouseButtonPressed(m_button))
		{
			m_p[m_pi++] = ge->GetMousePosition();
			m_pi %= m_p.size();
		}
	}
}

void DrawQuadrangle::SetPointsToMax()
{
	m_p[0] = POINT{ innerbounds.left, innerbounds.top };
	m_p[1] = POINT{ innerbounds.right, innerbounds.top };
	m_p[2] = POINT{ innerbounds.right, innerbounds.bottom };
	m_p[3] = POINT{ innerbounds.left, innerbounds.bottom };
}

void DrawQuadrangle::DrawSubQuadrangle(std::array<POINT, 5> p, unsigned r)
{
	auto *const ge = GameEngine::GetSingleton();
	for (unsigned i = 0; i < (p.size() - 1); ++i)
	{
		ge->DrawLine(p[i], p[i+1]);
		if (m_drawCircles)
			ge->FillEllipse(p[i], r, r);
	}
}

void DrawQuadrangle::Draw(RECT)
{
	auto *const ge = GameEngine::GetSingleton();
	std::array<POINT, 5> p;
	for (unsigned i = 0; i < m_p.size(); ++i)
		p[i] = m_p[i];
	p[p.size() - 1] = m_p[0];
	for (unsigned iDepth = 0; iDepth < m_depth; ++iDepth)
	{
		ge->SetColor(iDepth % 2 ? m_c2 : m_c1);
		DrawSubQuadrangle(p, iDepth % 2 ? m_r2 : m_r1);
		for (unsigned i = 0; i < m_p.size(); ++i)
		{
			p[i].x = (p[i].x + p[i + 1].x) / 2;
			p[i].y = (p[i].y + p[i + 1].y) / 2;
		}
		p[p.size() - 1] = p[0];
	}

}

POINT DrawQuadrangle::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += 0;
	res.x = std::max(res.x, sizehint.x);

	res.y += 0;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
