#pragma once

#include <GameWidget.h>

#include <TextBoxLimiter.h>
#include "SelectionsApi.h"

class SELECTIONSDLL_API SortTheNumbers :
	public GameWidget
{
public:
	SortTheNumbers();
	~SortTheNumbers();

private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	Button btnSort;
	LimitedTextBox txt1, txt2, txt3;
	int val1, val2, val3;
	bool valid;
};

