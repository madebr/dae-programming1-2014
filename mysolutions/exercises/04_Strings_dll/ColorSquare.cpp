#include "ColorSquare.h"

ColorSquare::ColorSquare(int defaultSize, COLOR defaultColor) :
	defaultSize(defaultSize), defaultColor(defaultColor),
	currentSize(defaultSize), currentColor(defaultColor),
	txtSize(LTBValType::LIMITINTEGER), btnIncrease(), btnDecrease(), btnReset(),
	btnBlue(), btnRed(), btnGreen(), btnYellow()
{
}

void ColorSquare::ApplyBounds()
{
	auto tip = GetSizingTip();
	int width = GetInnerBoundsWidth();
	int height = GetInnerBoundsHeight();
	tip.spacing = 0;
	auto wtip = GetTxtWidthTip(tip, width, 4);

	squareCenter = POINT{ innerbounds.left + width / 2, innerbounds.top + (height - 2 * tip.txtHeight) / 2 };

	int x = innerbounds.left, y = innerbounds.bottom - 2 * tip.txtHeight;
	const int dx = wtip.txtWidth, dy = tip.txtHeight;

	txtSize.SetBounds(x, y, wtip.txtWidth, tip.txtHeight);
	btnIncrease.SetBounds(x += dx, y, wtip.txtWidth, tip.txtHeight);
	btnDecrease.SetBounds(x += dx, y, wtip.txtWidth, tip.txtHeight);
	btnReset.SetBounds(x += dx, y, wtip.txtWidth, tip.txtHeight);

	x = innerbounds.left;
	y += dy;
	btnBlue.SetBounds(x, y, wtip.txtWidth, tip.txtHeight);
	btnRed.SetBounds(x += dx, y, wtip.txtWidth, tip.txtHeight);
	btnGreen.SetBounds(x += dx, y, wtip.txtWidth, tip.txtHeight);
	btnYellow.SetBounds(x += dx, y, wtip.txtWidth, tip.txtHeight);

	txtSize.SetText(String(currentSize));
	btnIncrease.SetText(String("Increase"));
	btnDecrease.SetText(String("Decrease"));
	btnReset.SetText(String("Reset"));

	btnBlue.SetBackColor(COLOR{ 0, 0, 255 });
	btnRed.SetBackColor(COLOR{ 255, 0, 0 });
	btnGreen.SetBackColor(COLOR{ 0, 255, 0 });
	btnYellow.SetBackColor(COLOR{ 255, 255, 0 });
}

ColorSquare::~ColorSquare()
{
}

void ColorSquare::Tick(double deltaTime)
{
	int newSize = currentSize;

	if (txtSize.IsEntered())
		newSize = txtSize.GetText().ToInteger();
	if (btnReset.IsPressed())
	{
		newSize = defaultSize;
		currentColor = defaultColor;
		txtSize.SetText(String(currentSize));
	}
	if (btnIncrease.IsPressed())
	{
		newSize += 5;
	}
	if (btnDecrease.IsPressed())
	{
		newSize -= 5;
	}

	if (newSize != currentSize)
	{
		if (newSize > 0)
		{
			currentSize = newSize;
			txtSize.SetText(String(currentSize));
		}
	}

	if (btnRed.IsPressed())
		currentColor = COLOR{ 255, 0, 0 };
	if (btnGreen.IsPressed())
		currentColor = COLOR{ 0, 255, 0 };
	if (btnBlue.IsPressed())
		currentColor = COLOR{ 0, 0, 255 };
	if (btnYellow.IsPressed())
		currentColor = COLOR{ 255, 255, 0 };
}

void ColorSquare::Draw(RECT r)
{
	GameEngine *const ge = GameEngine::GetSingleton();
	COLOR tmpColor = ge->GetColor();
	ge->SetColor(currentColor);
	int size_2 = currentSize / 2;
	ge->FillRect(squareCenter.x - size_2, squareCenter.y - size_2,
		squareCenter.x + (currentSize - size_2), squareCenter.y + (currentSize - size_2));
	ge->SetColor(tmpColor);
}

POINT ColorSquare::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}