#include "DiceThrow.h"

#include "SelectionsResources.h"
#include "ResourceLibrary.h"

DiceThrow::Dices::Dices()
{
	m_dices[0] = new Bitmap(KARAMBA(IDB_DIEWHITE1));
	m_dices[1] = new Bitmap(KARAMBA(IDB_DIEWHITE2));
	m_dices[2] = new Bitmap(KARAMBA(IDB_DIEWHITE3));
	m_dices[3] = new Bitmap(KARAMBA(IDB_DIEWHITE4));
	m_dices[4] = new Bitmap(KARAMBA(IDB_DIEWHITE5));
	m_dices[5] = new Bitmap(KARAMBA(IDB_DIEWHITE6));
}

DiceThrow::Dices::~Dices()
{
	for (auto &d : m_dices)
		delete d;
}

Bitmap *DiceThrow::Dices::operator[](unsigned index)
{
	return m_dices[index];
}

DiceThrow::DiceThrow(std::shared_ptr<Dices> dices, int nbDices) :
nbDices(nbDices),
m_dices(dices),
lastDraw(nbDices, -1),
data(5 * nbDices + 1, 0)
{
}

DiceThrow::~DiceThrow()
{
}

void DiceThrow::ApplyBounds()
{
}

void DiceThrow::Tick(double deltaTime)
{
	int sum = 0;
	for (int i = 0; i < nbDices; ++i)
	{
		int draw = rand() % 6;
		lastDraw[i] = draw;
		sum += draw;
	}
	data[sum]++;

	unsigned max = std::numeric_limits<unsigned>::max();
	if (data[sum] == max)
		SetBackground(COLOR{ 255, 0, 0 });
}

void DiceThrow::Draw(RECT r)
{
	auto tip = GetSizingTip();
	auto *const ge = GameEngine::GetSingleton();
	auto innerWidth = GetInnerBoundsWidth();
	auto innerHeight = GetInnerBoundsHeight();

	int dh = (*m_dices)[0]->GetHeight();
	int dw = (*m_dices)[0]->GetWidth();

	int x = innerbounds.left;
	int y = innerbounds.top + innerHeight / 2 - (nbDices * (dh + tip.spacing) - tip.spacing) / 2;

	for (unsigned draw : lastDraw)
	{
		ge->DrawBitmap((*m_dices)[draw], x, y);
		y += dh + tip.spacing;
	}

	int x1 = x + dw + tip.spacing;
	int x2 = x1 + tip.fontSize + tip.spacing;
	y = innerbounds.top + innerHeight / 2 - ((5 * nbDices + 1) * (tip.fontSize + tip.spacing) - tip.spacing) / 2;
	int dy = tip.fontSize + tip.spacing;
	
	unsigned maxdata = 0;
	for (auto s : data)
		maxdata = std::max(maxdata, s);
	int maxbar = innerWidth - dw - tip.fontSize - 2 * tip.spacing;
	for (int i = 0; i < 5 * nbDices + 1; ++i)
	{
		ge->DrawString(String(i + nbDices), x1, y);
		int barWidth = data[i] * maxbar / maxdata;
		if (barWidth)
			ge->FillRect(x2, y, x2 + barWidth, y + tip.fontSize);
		y += dy;
	}
}

POINT DiceThrow::SizeHint(POINT sizehint)
{
	auto hint = GameWidget::SizeHint();
	auto tip = GetSizingTip();

	hint.x += (*m_dices)[0]->GetWidth() + tip.fontSize + 2 * tip.spacing + 300;
	if (sizehint.x > hint.x)
		hint.x = sizehint.x;

	int diceHeight = nbDices * (tip.spacing + (*m_dices)[0]->GetHeight()) - tip.spacing;
	int graphHeight = (5 * nbDices + 1) * (tip.fontSize + tip.spacing) - tip.spacing;
	hint.y += std::max(diceHeight, graphHeight);
	if (sizehint.y > hint.y)
		hint.y = sizehint.y;

	return hint;
}
