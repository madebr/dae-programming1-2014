#include "Interest.h"



Interest::Interest(float initialAmount, float percentage) : GameWidget(), amount(initialAmount), percentage(percentage), txtAmount(LTBValType::LIMITDOUBLE), txtInterest(), txtAll(), btnExecute(), valid(false)
{
}

void Interest::ApplyBounds()
{
	auto tip = GetSizingTip();
	int width = GetInnerBoundsWidth() - tip.txtHeight - tip.spacing;;
	
	auto wtip = GetTxtWidthTip(tip, width, 2);

	int x = innerbounds.left + wtip.dx, y = innerbounds.top;

	txtAmount.SetBounds(x, y, wtip.txtWidth, tip.txtHeight);
	txtAmount.SetText(String(amount));
	y += tip.dy;

	txtInterest.SetEnabled(false);
	txtInterest.SetBounds(x, y, wtip.txtWidth, tip.txtHeight);
	y += 2 * tip.dy;

	txtAll.SetEnabled(false);
	txtAll.SetBounds(x, y, wtip.txtWidth, tip.txtHeight);

	x = innerbounds.right - tip.txtHeight, y = innerbounds.top;
	btnExecute.SetBounds(x, innerbounds.top, tip.txtHeight, 4 * tip.dy - tip.spacing);
	btnExecute.SetText(String("#"));
}

void Interest::updateValues()
{
	interest = amount * percentage / 100;
	amount_interest = amount + interest;
}

void Interest::Tick(double deltaTime)
{
	if (txtAmount.IsEntered() || btnExecute.IsPressed()) {
		valid = true;
		amount = txtAmount.GetText().ToDouble();
		updateValues();
		txtInterest.SetText(String(interest));
		txtAll.SetText(String(amount_interest));
	}
}

Interest::~Interest()
{
}

void Interest::Draw(RECT r)
{
	auto tip = GetSizingTip();
	int width = GetInnerBoundsWidth() - tip.txtHeight - tip.spacing;

	auto wtip = GetTxtWidthTip(tip, 2);

	GameEngine *const ge = GameEngine::GetSingleton();

	int x = innerbounds.left, y = innerbounds.top + tip.spacing;
	int x2 = innerbounds.left + wtip.dx;

	ge->DrawString(String("Amount w/o interest"), x, y);
	ge->DrawString(String("Interest"), x, y += tip.dy);
	ge->DrawString(String(percentage, 0) + String("% :") + (valid ? String(interest) : String()), x2, y += tip.dy);

	ge->DrawString(String("Amount w/ interest"), x, y += tip.dy);
	if (valid)
		ge->DrawString(String(amount_interest), x2, y += tip.dy);
}

POINT Interest::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}