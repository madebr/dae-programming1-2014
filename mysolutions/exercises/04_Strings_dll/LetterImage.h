#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API LetterImage :
	public GameWidget
{
public:
	LetterImage();
	~LetterImage();
	void Tick(double deltaTime);
	void Draw(RECT r);
	void ApplyBounds();
private:
	LimitedTextBox txtLetterToImage;
	Bitmap bmpLetters;
	short letterOffsetX, letterOffsetY;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};

