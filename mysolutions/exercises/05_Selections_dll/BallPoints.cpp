#include "BallPoints.h"

BallPoints::BallPoints() : txtInput(LTBValType::LIMITINTEGER, String("Amount")), txtOutput()
{
	txtOutput.SetEnabled(false);
}


BallPoints::~BallPoints()
{
}

void BallPoints::ApplyBounds()
{
	auto tip = GetSizingTip();
	auto wtip = GetTxtWidthTip(tip, GetInnerBoundsWidth(), 2);

	int x = innerbounds.left, y = innerbounds.top + tip.dy;
	txtInput.SetBounds(innerbounds.left, y, wtip.txtWidth, tip.txtHeight);
	txtOutput.SetBounds(innerbounds.left + wtip.dx, y, wtip.txtWidth, tip.txtHeight);

	UpdateOutput();
}

void BallPoints::UpdateOutput()
{
	String strIn = txtInput.GetText();
	int nb = strIn.ToInteger();
	double costPiece;
	if (nb < 30)
		costPiece = 3;
	else if (nb < 100)
		costPiece = 2.5;
	else if (nb < 201)
		costPiece = 2.25;
	else
		costPiece = 2.1;
	txtOutput.SetText(String("Price: ") + String(costPiece * nb));
}

void BallPoints::Tick(double deltaTime)
{
	if (txtInput.IsEntered())
	{
		UpdateOutput();
	}
}

void BallPoints::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	ge->DrawString(String("Ballpoints"), innerbounds.left, innerbounds.top + tip.spacing);
}

POINT BallPoints::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	res.x += 200;
	res.x = std::max(res.x, sizehint.x);

	auto tip = GetSizingTip();
	res.y += 2 * tip.dy - tip.spacing;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
