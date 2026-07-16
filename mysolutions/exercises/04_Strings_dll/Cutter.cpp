#include "Cutter.h"

Cutter::Cutter() : GameWidget(), txtInput(), txtFrom(LTBValType::LIMITINTEGER), txtTill(LTBValType::LIMITINTEGER), txtSubStr(), btnCut()
{
}

Cutter::~Cutter()
{
}

void Cutter::ApplyBounds()
{
	auto tip = GetSizingTip();
	int width = GetInnerBoundsWidth();
	auto wtip = GetTxtWidthTip(tip, width, 4);

	int x = innerbounds.left, y = innerbounds.top, dy = tip.dy;

	txtInput.SetBounds(x, y, width, tip.txtHeight);

	txtFrom.SetBounds(x + wtip.dx, y += dy, wtip.txtWidth, tip.txtHeight);
	txtTill.SetBounds(x + 3 * wtip.dx, y, wtip.txtWidth, tip.txtHeight);

	txtSubStr.SetBounds(x, y += dy, width, tip.txtHeight);
	btnCut.SetBounds(x, y += dy, width, tip.txtHeight);

	txtInput.SetEnabled(false);
	txtSubStr.SetEnabled(false);

	btnCut.SetText(String("Cut out"));

	SetText();
}

Cutter *Cutter::SetText(String txt)
{
	txtInput.SetText(txt);
	return this;
}

#include <iostream>

void Cutter::Tick(double deltaTime)
{
	if (txtFrom.IsEntered() || txtTill.IsEntered() || btnCut.IsPressed())
	{
		String fromStr = txtFrom.GetText();
		String tillStr = txtTill.GetText();
		if ((fromStr.Length() == 0) || (tillStr.Length() == 0))
			return;
		int from = fromStr.ToInteger();
		int till = tillStr.ToInteger() + 1;

		String txt = txtInput.GetText();
		int txtLen = txt.Length();

		do {
			if (from < 0)
			{
				if (till < 0)
					till = 0;
				else if (till > txtLen)
					till = txtLen;
				from = 0;
			}
			else if (from > txtLen)
			{
				from = 0;
				till = 0;
			}
			else if (from > till)
			{
				from = 0;
				till = 0;
			}
			else if (till > txtLen)
				till = txtLen;
		} while (0);

		String subStr = txt.SubStr(from, till - from);
		txtSubStr.SetText(subStr);
	}
}

void Cutter::Draw(RECT r)
{
	GameEngine *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	const int width = GetInnerBoundsWidth();
	auto wtip = GetTxtWidthTip(tip, width, 4);

	int x = innerbounds.left, y = innerbounds.top + tip.spacing;

	ge->DrawString(String("From index:"), x, y += tip.dy);
	ge->DrawString(String("Till index:"), x  += 2 * wtip.dx, y);
}

POINT Cutter::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}