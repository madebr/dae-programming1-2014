#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API Calculator :
	public GameWidget
{
public:
	Calculator();
	~Calculator();
	void ApplyBounds();
	void Tick(double deltaTime);
	void Draw(RECT r);
private:
	LimitedTextBox txtLhs, txtRhs;
	TextBox txtRes;
	Button btnPlus, btnMinus, btnCross, btnSlash, btnMod;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};

