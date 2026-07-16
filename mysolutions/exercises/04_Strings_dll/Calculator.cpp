#include "Calculator.h"

#define FONTSIZE 20
#define SPACING 10

Calculator::Calculator() : txtLhs(LTBValType::LIMITDOUBLE), txtRhs(LTBValType::LIMITDOUBLE)
{
}


Calculator::~Calculator()
{
}

void Calculator::Tick(double deltaTime)
{
	#define strLhs txtLhs.GetText()
	#define strRhs txtRhs.GetText()

	if (btnPlus.IsPressed())
		txtRes.SetText(String(strLhs.ToInteger() + strRhs.ToInteger()));
	if (btnMinus.IsPressed())
		txtRes.SetText(String(strLhs.ToInteger() - strRhs.ToInteger()));
	if (btnCross.IsPressed())
		txtRes.SetText(String(strLhs.ToInteger() * strRhs.ToInteger()));
	if (btnSlash.IsPressed()) {
		int div = txtRhs.GetText().ToInteger();
		if (div)
			txtRes.SetText(String(strLhs.ToInteger() / div));
	}
	if (btnMod.IsPressed())
	{
		int rhs = strRhs.ToInteger();
		if (rhs)
			txtRes.SetText(String(strLhs.ToInteger() % rhs));
	}
	#undef strLhs
	#undef strRhs
}

void Calculator::Draw(RECT r)
{
}

void Calculator::ApplyBounds()
{
	auto tip = GetSizingTip(FONTSIZE, SPACING);
	const int width = GetInnerBoundsWidth();
	auto wtip = GetTxtWidthTip(tip, width, 2);

	int x = innerbounds.left, y = innerbounds.top;

	txtLhs.SetBounds(x, y, width, tip.txtHeight);
	txtLhs.SetFont(String("Consolas"), FONTSIZE);
	txtRhs.SetBounds(x, y += tip.dy, width, tip.txtHeight);
	txtRhs.SetFont(String("Consolas"), FONTSIZE);

	btnPlus.SetBounds(x, y += tip.dy, wtip.txtWidth, tip.txtHeight);
	btnPlus.SetText(String("+"));
	btnPlus.SetFont(String("Consolas"), FONTSIZE);

	btnMinus.SetBounds(x + wtip.dx, y, wtip.txtWidth, tip.txtHeight);
	btnMinus.SetText(String("-"));
	btnMinus.SetFont(String("Consolas"), FONTSIZE);

	btnCross.SetBounds(x, y += tip.dy, wtip.txtWidth, tip.txtHeight);
	btnCross.SetText(String("x"));
	btnCross.SetFont(String("Consolas"), FONTSIZE);

	btnSlash.SetBounds(x + wtip.dx, y, wtip.txtWidth, tip.txtHeight);
	btnSlash.SetText(String("/"));
	btnSlash.SetFont(String("Consolas"), FONTSIZE);

	btnMod.SetBounds(x, y += tip.dy, wtip.txtWidth, tip.txtHeight);
	btnMod.SetText(String("%"));
	btnMod.SetFont(String("Consolas"), FONTSIZE);

	txtRes.SetBounds(x, y += tip.dy, width, tip.txtHeight);
	txtRes.SetEnabled(false);
	txtRes.SetFont(String("Consolas"), FONTSIZE);
}

POINT Calculator::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}