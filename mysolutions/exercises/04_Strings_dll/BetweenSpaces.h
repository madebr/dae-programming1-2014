#pragma once
#include "GameWidget.h"

#include "StringsApi.h"

class STRINGSSDLL_API BetweenSpaces :
	public GameWidget
{
public:
	BetweenSpaces();
	~BetweenSpaces();
	void Tick(double deltaTime);
	void Draw(RECT r);
	void ApplyBounds();
private:
	TextBox txtInput;
	String strSubStr;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};
