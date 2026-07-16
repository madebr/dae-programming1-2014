#include "LUT.h"


LUT::LUT()
	: m_from(0), m_to(0), m_step(0), m_lookups()
{
}

LUT::~LUT()
{
}

void LUT::setLookups(const std::vector<lookup> &lookups)
{
	m_lookups = lookups;
}

void LUT::setRange(int from, int to, int step)
{
	m_from = from;
	m_to = to;
	m_step = step;
}

void LUT::ApplyBounds()
{

}
void LUT::Tick(double deltaTime)
{

}

#define DX 60

void LUT::Draw(RECT r)
{
	auto tip = GetSizingTip();
	int x = innerbounds.left, y0 = innerbounds.top;
	int dx = DX + tip.spacing, dy = tip.fontSize;

	auto *const ge = GameEngine::GetSingleton();

	for (lookup &l : m_lookups) {
		int y = y0;
		ge->DrawString(l.title, x, y);
		y += dy;
		for (int v = m_from; v < m_to; v += m_step)
			ge->DrawString(l.func(v), x, y += dy);
		x += dx;
	}
}

POINT LUT::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += m_lookups.size() * (DX);
	res.x = std::max(res.x, sizehint.x);

	res.y += tip.fontSize * (2 + (m_to - m_from) / m_step) - tip.spacing;
	res.y = std::max(res.y, sizehint.y);
	return res;
}

AlphabetLUT::AlphabetLUT() : LUT()
{
	setRange('a', 'z' + 1, 1);
	std::vector<lookup> lookups;
	lookup l1;
	l1.title = String("Alphabet");
	l1.func = [](int param)->String{return String(TCHAR(param)); };
	lookups.push_back(l1);

	setLookups(lookups);
}

AlphabetLUT::~AlphabetLUT()
{
}

CosSineLUT::CosSineLUT() : LUT()
{
	setRange(0, 180 + 1, 10);
	std::vector<lookup> lookups;
	lookup l;
	l.title = String("Degrees");
	l.func = [](int param)->String{return String(param); };
	lookups.push_back(l);

	l.title = String("Radians");
	l.func = [](int param)->String{return String(param * M_PI / 180); };
	lookups.push_back(l);

	l.title = String("cosine");
	l.func = [](int param)->String{return String(cos(param * M_PI / 180)); };
	lookups.push_back(l);

	l.title = String("sine");
	l.func = [](int param)->String{return String(sin(param * M_PI / 180)); };
	lookups.push_back(l);

	setLookups(lookups);
}

CosSineLUT::~CosSineLUT()
{
}
