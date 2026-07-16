#include "FractalTree.h"


FractalTree::FractalTree(unsigned looptime, float l0, float a0, float abranch1, float abranch2, float lbranch1, float lbranch2) :
m_looptime(looptime),
m_l0(l0), m_a0(a0),
m_abranch1max(abranch1), m_abranch2max(abranch2),
m_lbranch1(lbranch1), m_lbranch2(lbranch2),
m_abranch1(m_abranch1max), m_abranch2(m_abranch2max),
m_time(0)
{
}

FractalTree::~FractalTree()
{
}

void FractalTree::ApplyBounds()
{

}

void FractalTree::Tick(double deltaTime)
{
	m_time += deltaTime;
	auto factor = static_cast<float>(cos(2 * M_PI * m_time / m_looptime));
	m_abranch1 = m_abranch1max * factor;
	m_abranch2 = m_abranch2max * factor;
}

void FractalTree::Draw(RECT r)
{
	DrawTree(GetCenter().x, innerbounds.bottom, m_l0, m_a0);
}

void FractalTree::DrawTree(int x, int y, float length, float angle)
{
	if (length < 3)
		return;
	auto *const ge = GameEngine::GetSingleton();
	POINT end{ static_cast<LONG>(x + length * cos(angle)),
		static_cast<LONG>(y + length * sin(angle)) };
	ge->DrawLine(x, y, end.x, end.y);
	DrawTree(end.x, end.y, length * m_lbranch1, angle + m_abranch1);
	DrawTree(end.x, end.y, length * m_lbranch2, angle + m_abranch2);

}

POINT FractalTree::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	auto multi = static_cast<LONG>(m_l0 / (1 - std::max(m_lbranch1, m_lbranch2)));

	res.x += 2 * multi;
	res.x = std::max(res.x, sizehint.x);

	res.y += multi;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
