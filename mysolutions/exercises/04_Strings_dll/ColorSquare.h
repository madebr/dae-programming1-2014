#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API ColorSquare :
	public GameWidget
{
public:
	ColorSquare(int defaultSize = 100, COLOR defaultCOLOR = COLOR{127, 127, 127});
	~ColorSquare();
	void Tick(double deltaTime);
	void Draw(RECT r);
	void ApplyBounds();
private:
	const int defaultSize;
	const COLOR defaultColor;
	COLOR currentColor;
	int currentSize;
	LimitedTextBox txtSize;
	Button btnIncrease, btnDecrease, btnReset;
	Button btnBlue, btnRed, btnGreen, btnYellow;
	POINT squareCenter;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};

