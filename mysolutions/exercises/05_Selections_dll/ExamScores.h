#pragma once
#include "GameWidget.h"

#include <array>

#include "TextBoxLimiter.h"

#include "SelectionsApi.h"

class SELECTIONSDLL_API ExamScores :
	public GameWidget
{
public:
	ExamScores();
	~ExamScores();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	String strScoresSoFar;
	LimitedTextBox txtInput;
	std::array<int, 8> arrScores;
	int total;
};

