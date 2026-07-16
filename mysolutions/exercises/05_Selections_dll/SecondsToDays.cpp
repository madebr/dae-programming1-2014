#include "SecondsToDays.h"

SecondsToDays::SecondsToDays() : txtInput(LTBValType::LIMITINTEGER), days(0), hours(0), minutes(0), seconds(-1)
{
}

SecondsToDays::~SecondsToDays()
{
}

void SecondsToDays::ApplyBounds()
{
	auto tip = GetSizingTip();
	txtInput.SetBounds(innerbounds.left, innerbounds.top + tip.dy, GetInnerBoundsWidth() , tip.txtHeight);
}

void  SecondsToDays::Tick(double deltaTime)
{
	if (txtInput.IsEntered())
	{
		String str = txtInput.GetText();
		if (str.Length() == 0)
		{
			seconds = -1;
			return;
		}
		else
		{
			int s = str.ToInteger();
			if (s < 0)
			{
				seconds = -1;
				return;
			}
			auto div = ldiv(s, 60);
			seconds = static_cast<unsigned char>(div.rem);
			int m = div.quot;

			div = ldiv(m, 60);
			minutes = static_cast<unsigned char>(div.rem);
			int h = div.quot;

			div = ldiv(h, 24);
			hours = static_cast<unsigned char>(div.rem);
			days = div.quot;
		}
	}
}

void SecondsToDays::Draw(RECT r)
{
	auto tip = GetSizingTip();
	auto *const ge = GameEngine::GetSingleton();

	ge->DrawString(String("Enter the seconds"), innerbounds.left, innerbounds.top + tip.spacing);

	if (seconds >= 0)
	{
		int x = innerbounds.left, y = innerbounds.top + 2 * tip.dy, dy = tip.fontSize + tip.spacing;
		ge->DrawString(String("Days: ") + String(days), innerbounds.left, y);
		ge->DrawString(String("Hours: ") + String(hours), x, y += dy);
		ge->DrawString(String("Minutes: ") + String(minutes), x, y += dy);
		ge->DrawString(String("Seconds: ") + String(seconds), x, y += dy);
	}
}

POINT SecondsToDays::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	res.x += 115;
	res.x = std::max(res.x, sizehint.x);

	auto tip = GetSizingTip();
	res.y += 2 * tip.dy + 4 * (tip.fontSize + tip.spacing);
	res.y = std::max(sizehint.y, res.y);
	return res;
}
