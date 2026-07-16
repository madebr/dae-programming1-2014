#pragma once

#include "GameEngine.h"
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API Interest : public GameWidget
{
public:
	Interest(float initialAmount = 2000., float percentage = 2.);
	Interest(const Interest &) = delete;
	~Interest();

	void setPosition(POINT pos);
	void Draw(RECT r);
	void Tick(double deltaTime);
	void ApplyBounds();
private:
	double amount;
	float percentage;
	double interest, amount_interest;
	bool valid;
	LimitedTextBox txtAmount;
	TextBox txtInterest, txtAll;
	Button btnExecute;

	void updateValues();

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};
