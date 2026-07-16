#include "LargestOfTwo.h"


LargestOfTwo::LargestOfTwo() :
txtBox1(LTBValType::LIMITINTEGER),
txtBox2(LTBValType::LIMITINTEGER),
btnLargest(),
btnRandomize()
{
}


LargestOfTwo::~LargestOfTwo()
{
}

POINT LargestOfTwo::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	res.x += 200;
	res.x = std::max(res.x, sizehint.x);

	auto tip = GetSizingTip();
	res.y += 3 * tip.dy - tip.spacing;
	res.y = std::max(res.y, sizehint.y);
	return res;
}

void LargestOfTwo::ApplyBounds()
{
	auto tip = GetSizingTip();
	auto wtip = GetTxtWidthTip(tip, GetInnerBoundsWidth(), 2);

	int y = innerbounds.top;
	int x2 = innerbounds.left + wtip.dx;

	txtBox1.SetBounds(innerbounds.left, y, wtip.txtWidth, tip.txtHeight);
	btnLargest.SetBounds(x2, y, wtip.txtWidth, tip.txtHeight);

	y += tip.dy;
	txtBox2.SetBounds(innerbounds.left, y, wtip.txtWidth, tip.txtHeight);
	btnRandomize.SetBounds(x2, y, wtip.txtWidth, tip.txtHeight);

	btnLargest.SetText(String("Largest"));
	btnRandomize.SetText(String("Randomize"));
}

#define DEFAULTCOLOR COLOR{240, 240, 240}

void LargestOfTwo::Randomize()
{
	txtBox1.SetText(String(2 + rand() % 7));
	txtBox2.SetText(String(2 + rand() % 7));
	txtBox1.SetBackColor(DEFAULTCOLOR);
	txtBox2.SetBackColor(DEFAULTCOLOR);
}

void LargestOfTwo::Tick(double deltaTime)
{
	if (btnRandomize.IsPressed())
	{
		Randomize();
	}

	if (btnLargest.IsPressed())
	{
		bool b1 = true, b2 = true;
		if ((txtBox1.GetText().Length() == 0) || (txtBox2.GetText().Length() ==0)) {
			b1 = false;
			b2 = false;
		}
		int i1 = txtBox1.GetText().ToInteger(), i2 = txtBox2.GetText().ToInteger();
		if (i1 > i2)
			b2 = false;
		else if (i1 < i2)
			b1 = false;
		if (b1)
			OutputDebugStringA("The largest number is in the first textbox\n");
		if (b2)
			OutputDebugStringA("The largest number is in the second textbox\n");
		if (b1 && b2)
			OutputDebugStringA("Both numbers are equal\n");

		txtBox1.SetBackColor(b1 ? GREEN : DEFAULTCOLOR);
		txtBox2.SetBackColor(b2 ? GREEN : DEFAULTCOLOR);
	}
}

void LargestOfTwo::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	ge->DrawString(String("Largest of two"), innerbounds.left, innerbounds.top + tip.spacing);
}

