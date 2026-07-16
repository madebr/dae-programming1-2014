#include "MonthOfTheYear.h"


MonthOfTheYear::MonthOfTheYear() : txtInMonth(LTBValType::LIMITINTEGER, String("Month number")), txtInYear(LTBValType::LIMITINTEGER, String("Year")), txtOutMonth(), txtOutDays()
{
	txtOutMonth.SetEnabled(false);
	txtOutDays.SetEnabled(false);
}


MonthOfTheYear::~MonthOfTheYear()
{
}

void MonthOfTheYear::ApplyBounds()
{
	auto tip = GetSizingTip();
	auto wtip = GetTxtWidthTip(tip, GetInnerBoundsWidth(), 2);

	int x0 = innerbounds.left;
	int y0 = innerbounds.top + tip.dy;
	int x1 = x0 + wtip.dx;
	int y1 = y0 + tip.dy;

	txtInMonth.SetBounds(x0, y0, wtip.txtWidth, tip.txtHeight);
	txtInYear.SetBounds(x0, y1, wtip.txtWidth, tip.txtHeight);
	txtOutMonth.SetBounds(x1, y0, wtip.txtWidth, tip.txtHeight);
	txtOutDays.SetBounds(x1, y1, wtip.txtWidth, tip.txtHeight);

	UpdateMonth(false);
	UpdateDays();
}

bool MonthOfTheYear::UpdateMonth(bool loop)
{
	if (!loop)
	{
		txtOutMonth.SetText(String("Month"));
		return true;
	}
	int nb = txtInMonth.GetText().ToInteger();
	const char *mStr;
	switch (nb)
	{
	case 1: mStr = "January"; break;
	case 2: mStr = "February"; break;
	case 3: mStr = "March"; break;
	case 4: mStr = "April"; break;
	case 5: mStr = "May"; break;
	case 6: mStr = "June"; break;
	case 7: mStr = "July"; break;
	case 8: mStr = "August"; break;
	case 9: mStr = "September"; break;
	case 10: mStr = "October"; break;
	case 11: mStr = "November"; break;
	case 12: mStr = "December"; break;
	default:
		if (loop)
			txtInMonth.SetBackColor(COLOR{ 255, 0, 0 });
		return false;
	}
	if (loop)
		txtInMonth.SetDefaultBackColor();

	txtOutMonth.SetText(String(mStr));
	return true;
}

bool MonthOfTheYear::UpdateDays()
{
	int month = txtInMonth.GetText().ToInteger();
	int year = txtInYear.GetText().ToInteger();

	int nb;
	switch (month)
	{
	case 1: nb = 31; break;
	case 2: {
		if (year % 4)
			nb = 28;
		else if (year % 100)
			nb = 29;
		else if (year % 400)
			nb = 29;
		else
			nb = 29;
		break;
	}
	case 3: nb = 31; break;
	case 4: nb = 30; break;
	case 5: nb = 30; break;
	case 6: nb = 30; break;
	case 7: nb = 30; break;
	case 8: nb = 30; break;
	case 9: nb = 30; break;
	case 10: nb = 30; break;
	case 11: nb = 30; break;
	case 12: nb = 30; break;
	default:
		txtOutDays.SetText(String("??"));
		return false;
	}

	txtOutDays.SetText(String(nb));
	return true;
}

void MonthOfTheYear::Tick(double deltaTime)
{
	if (txtInMonth.IsEntered() || txtInYear.IsEntered())
		if (UpdateMonth(true))
			UpdateDays();
}

void MonthOfTheYear::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	ge->DrawString(String("Month of the year"), innerbounds.left, innerbounds.top + tip.spacing);
}

POINT MonthOfTheYear::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	res.x += 200;
	res.x = std::max(res.x, sizehint.x);

	auto tip = GetSizingTip();
	res.y += 3 * tip.dy - tip.spacing;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
