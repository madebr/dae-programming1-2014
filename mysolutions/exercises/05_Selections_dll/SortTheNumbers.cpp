#include "SortTheNumbers.h"

#include <algorithm>
#include <array>

SortTheNumbers::SortTheNumbers() : btnSort(), txt1(LTBValType::LIMITINTEGER), txt2(LTBValType::LIMITINTEGER), txt3(LTBValType::LIMITINTEGER), valid(false)
{
}


SortTheNumbers::~SortTheNumbers()
{
}

void SortTheNumbers::ApplyBounds()
{
	auto tip = GetSizingTip();
	auto innerWidth = GetInnerBoundsWidth();
	auto wtip = GetTxtWidthTip(tip, innerWidth, 2);

	int x = innerbounds.left, y = innerbounds.top;
	btnSort.SetBounds(x, y, innerWidth, tip.txtHeight);
	btnSort.SetText(String("Sort the numbers"));

	txt1.SetBounds(x, y += tip.dy, wtip.txtWidth, tip.txtHeight);
	txt2.SetBounds(x, y += tip.dy, wtip.txtWidth, tip.txtHeight);
	txt3.SetBounds(x, y += tip.dy, wtip.txtWidth, tip.txtHeight);
}

void SortTheNumbers::Tick(double deltaTime)
{
	if (btnSort.IsPressed())
	{
		std::array<int, 3> tmp;
		tmp[0] = txt1.GetText().ToInteger();
		tmp[1] = txt2.GetText().ToInteger();
		tmp[2] = txt3.GetText().ToInteger();

		std::sort(tmp.begin(), tmp.end());

		val1 = tmp[0];
		val2 = tmp[1];
		val3 = tmp[2];

		valid = true;
	}
}

void SortTheNumbers::Draw(RECT r)
{
	if (valid)
	{
		auto tip = GetSizingTip();
		auto wtip = GetTxtWidthTip(tip, GetInnerBoundsWidth(), 2);
		int x = innerbounds.left + wtip.dx, y = innerbounds.top + tip.dy + tip.spacing;

		GameEngine *const ge = GameEngine::GetSingleton();
		ge->DrawString(String(val1), x, y);
		ge->DrawString(String(val2), x, y += tip.dy);
		ge->DrawString(String(val3), x, y += tip.dy);
	}
}

POINT SortTheNumbers::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	res.x += 140;
	res.x = std::max(res.x, sizehint.x);

	auto tip = GetSizingTip();
	res.y += 4 * tip.dy - tip.spacing;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
