#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API StringFinder : public GameWidget
{
public:
	StringFinder();
	~StringFinder();
	void Tick(double deltaTime);
	void Draw(RECT r);
protected:
	void ApplyBounds();
private:
	TextBox txtInput;
	LimitedTextBox txtWhat;
	int length, firstPos, lastPos;
	String what;
	void forceTick();

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};

