#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API DigitImage :
	public GameWidget
{
public:
	DigitImage();
	~DigitImage();
	void Tick(double deltaTime);
	void Draw(RECT r);
	void ApplyBounds();
private:
	LimitedTextBox txtDigitToImage;
	Bitmap bmpDigits;
	int digitOffset;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};

