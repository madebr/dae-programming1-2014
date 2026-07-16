#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API Cutter : public GameWidget
{
public:
	Cutter();
	~Cutter();
	Cutter *SetText(String strInput = String{ "GameDevelopment in DAE" });
	void Draw(RECT r);
	void Tick(double deltaTime);
	void SetBounds(int left, int top, int width, int height);
	void ApplyBounds();
private:
	void forceTick();
	LimitedTextBox txtFrom, txtTill;
	TextBox txtInput, txtSubStr;
	Button btnCut;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};

