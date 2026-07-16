#pragma once

#include "GameWidget.h"

#include "TextBoxLimiter.h"

#include "SelectionsApi.h"

class SELECTIONSDLL_API MonthOfTheYear :
	public GameWidget
{
public:
	MonthOfTheYear();
	~MonthOfTheYear();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	LimitedTextBox txtInMonth;
	LimitedTextBox txtInYear;
	TextBox txtOutMonth;
	TextBox txtOutDays;

	bool UpdateMonth(bool loop);
	bool UpdateDays();
};

