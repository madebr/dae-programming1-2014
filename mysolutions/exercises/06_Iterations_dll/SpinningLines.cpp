#include "SpinningLines.h"

#define DEFAULTSIZE 200
#define DEFAULTSTRIDE 10

SpinningLines::SpinningLines(COLOR c0, COLOR c1, COLOR c2, COLOR c3) :
m_stride(DEFAULTSTRIDE), m_size(DEFAULTSIZE)
{
	m_color[0] = c0;
	m_color[1] = c1;
	m_color[2] = c2;
	m_color[3] = c3;
}

SpinningLines::~SpinningLines()
{
}

void SpinningLines::increaseSize(double increment)
{
	double size = m_size + increment;
	if ((size >= m_stride)
		&& (size <= GetInnerBoundsWidth())
		&& (size <= GetInnerBoundsHeight()))
			m_size = size;
}

void SpinningLines::increaseStride(double increment)
{
	double stride = m_stride +increment;
	if ((stride > 0) && (stride <= m_size))
		m_stride = stride;
}

double SpinningLines::getSize() const
{
	return m_size;
}

double SpinningLines::getStride() const
{
	return m_stride;
}

void SpinningLines::ApplyBounds()
{

}

void SpinningLines::Tick(double deltaTime)
{

}

#include <array>
#include <tuple>

void SpinningLines::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	COLOR original = ge->GetColor();

	std::array < std::tuple < DOUBLE2, DOUBLE2, bool, COLOR>, 4 > states;

	{
		POINT center = GetCenter();
		double size_2 = m_size / 2;
		DOUBLE2 p0{ center.x - size_2, center.y - size_2 };
		DOUBLE2 p1{ center.x + size_2, center.y - size_2 };
		DOUBLE2 p2{ center.x + size_2, center.y + size_2 };
		DOUBLE2 p3{ center.x - size_2, center.y + size_2 };
		states[0] = std::make_tuple(p0, p1, true,  m_color[0]);
		states[1] = std::make_tuple(p3, p2, false, m_color[1]);
		states[2] = std::make_tuple(p3, p0, true,  m_color[2]);
		states[3] = std::make_tuple(p0, p3, false, m_color[3]);
	}

	for (auto tup : states)
	{
		DOUBLE2 p0(std::get<0>(tup));
		double p0_end = p0.x + m_size;
		DOUBLE2 p1(std::get<1>(tup));
		bool p2_dy = std::get<2>(tup);
		double p1_end = p1.y + (p2_dy ? m_size : -m_size);
		double p1_dy = p2_dy ? m_stride : -m_stride;
		ge->SetColor(std::get<3>(tup));
		for (; p0.x < p0_end; p0.x += m_stride)
		{
			ge->DrawLine(p0, p1);
			p1.y += p1_dy;
		}
		p0.x = p0_end; p1.y = p1_end;
		ge->DrawLine(p0, p1);
	}

	ge->SetColor(original);
}

POINT SpinningLines::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += DEFAULTSIZE;
	res.x = std::max(res.x, sizehint.x);

	res.y += DEFAULTSIZE;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
