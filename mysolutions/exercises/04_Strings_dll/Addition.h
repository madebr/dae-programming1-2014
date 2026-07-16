#pragma once
#include "GameWidget.h"

#include "StringsApi.h"

class STRINGSSDLL_API Addition :
	public GameWidget
{
public:
	Addition();
	~Addition();
	void Tick(double deltaTime);
	void Draw(RECT r);
	void ApplyBounds();
private:
	TextBox txtInput;
	String strRes;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};
