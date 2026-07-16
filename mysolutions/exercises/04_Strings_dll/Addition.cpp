#include "Addition.h"


Addition::Addition()
{
}


Addition::~Addition()
{
}

void Addition::Tick(double deltaTime)
{
	if (txtInput.IsEntered())
	{
		String txt = txtInput.GetText();
		int plusPos = txt.Find('+');
		if (plusPos < 0) {
			strRes = String();
			return;
		}
		double lhs = txt.SubStr(0, plusPos).ToDouble();
		double rhs = txt.SubStr(plusPos + 1, txt.Length() - (plusPos + 1)).ToDouble();
		double res = lhs + rhs;
		strRes = String(lhs) + String(" + ") + String(rhs) + String(" = ") + String(res);
	}
}

void Addition::Draw(RECT r)
{
	auto const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	const int x = innerbounds.left, y = innerbounds.top + tip.spacing;

	ge->DrawString(String("Enter addition in the form 3.45 + 4.23"), x, y);

	ge->DrawString(strRes, x, y + 2 * tip.dy);
}

void Addition::ApplyBounds()
{
	auto tip = GetSizingTip();
	auto wtip = GetTxtWidthTip(tip, GetInnerBoundsWidth(), 2);

	txtInput.SetBounds(innerbounds.left, innerbounds.top + tip.dy, wtip.txtWidth, tip.txtHeight);
}

POINT Addition::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}