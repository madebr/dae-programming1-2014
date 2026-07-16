#pragma once
#include "GameWidget.h"

#include <TextBoxLimiter.h>

#include "SelectionsApi.h"

class SELECTIONSDLL_API BallPoints :
	public GameWidget
{
public:
	BallPoints();
	~BallPoints();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	LimitedTextBox txtInput;
	TextBox txtOutput;

	void UpdateOutput();
};

