#include "BetweenSpaces.h"

BetweenSpaces::BetweenSpaces() : strSubStr()
{
}


BetweenSpaces::~BetweenSpaces()
{
}

void BetweenSpaces::Tick(double deltaTime)
{
	const String res1 = String("Text between first and last space:\n'");
	if (txtInput.IsEntered())
	{
		String txt = txtInput.GetText();
		int first = txt.Find(' ');
		if (first < 0)
		{
			strSubStr = String();
			return;
		}
		int last = txt.Rfind(' ');
		if (last < 0)
		{
			strSubStr = String();
			return;
		}
		if (first == last)
		{
			strSubStr = String();
			return;
		}
		first++;
		String sub = txt.SubStr(first, last - first);
		strSubStr = res1 + sub + String("'");
	}
}

void BetweenSpaces::Draw(RECT r)
{
	auto const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	int x = innerbounds.left, y = innerbounds.top + tip.spacing;

	ge->DrawString(String("Enter at least three words"), x, y);


	ge->DrawString(strSubStr, x, y += 2 * tip.dy, innerbounds.right, innerbounds.bottom);
}

void BetweenSpaces::ApplyBounds()
{
	auto tip = GetSizingTip();
	const int width = GetInnerBoundsWidth();
	auto wtip = GetTxtWidthTip(tip, width, 2);
	txtInput.SetBounds(innerbounds.left, innerbounds.top + tip.dy, wtip.txtWidth, tip.txtHeight);
}

POINT BetweenSpaces::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}