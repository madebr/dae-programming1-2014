#include "ColumnChart.h"


ColumnChart::ColumnChart() : m_data()
{
	m_data["Ann"] = 80;
	m_data["Jan"]= 125;
	m_data["Sara"] = 100;
	m_data["Tom"] = 135;
}


ColumnChart::ColumnChart(const std::map<std::string, unsigned> &data) : m_data(data)
{
}

ColumnChart::~ColumnChart()
{
}

void ColumnChart::ApplyBounds()
{

}

void ColumnChart::Tick(double deltaTime)
{

}

#define ITEMWIDTH 40

void ColumnChart::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	const COLOR colors[] =
	{
		COLOR{ 25, 25, 112 },
		COLOR{3, 112, 255},
		COLOR{0, 100, 0},
		COLOR{60, 179, 113},
	};

	auto it = m_data.begin();
	const unsigned bottom_graph = innerbounds.bottom - tip.fontSize;
	for (unsigned i = 0, x = innerbounds.left, xn = x + ITEMWIDTH; i < m_data.size(); ++i, ++it, x = xn, xn += ITEMWIDTH)
	{
		ge->SetColor(colors[i % sizeof(colors)]);
		auto top = bottom_graph - it->second;
		ge->FillRect(POINT{ static_cast<LONG>(x), static_cast<LONG>(top) }, POINT{ static_cast<LONG>(xn), static_cast<LONG>(bottom_graph) });
		ge->SetColor(WHITE);
		auto s = String(it->second);
		auto ss = s.DrawSize();
		ge->DrawString(s, x + (ITEMWIDTH - ss.y) / 2, top);
		ge->SetColor(BLACK);
		s = String(it->first.c_str());
		ss = s.DrawSize();
		ge->DrawString(s, x + (ITEMWIDTH - ss.y) / 2, bottom_graph);
	}

}

#include <algorithm>
template<class T>
bool compare_map(const T &i1, const T &i2)
{
	return i1.second < i2.second;
}

POINT ColumnChart::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += ITEMWIDTH * m_data.size();
	res.x = std::max(res.x, sizehint.x);

	if (m_data.size())
	{
		auto maxpos = std::max_element(m_data.begin(), m_data.end(), compare_map<decltype(*m_data.begin())>);
		res.y += maxpos->second;
		res.y += tip.fontSize;
	}
	res.y = std::max(res.y, sizehint.y);
	return res;
}

POINT ColumnChart::Resizable()
{
	return POINT{ 0, 0 };
}
