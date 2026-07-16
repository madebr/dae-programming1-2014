#pragma once

#include "GameWidget.h"

#include <TextBoxLimiter.h>

#include "SelectionsApi.h"

class SELECTIONSDLL_API SecondsToDays :
	public GameWidget
{
public:
	SecondsToDays();
	~SecondsToDays();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
#pragma warning(push)
#pragma warning(disable:4251)
	LimitedTextBox txtInput;
#pragma warning(pop)
	int days;
	signed char seconds;
	unsigned char hours, minutes;
};
