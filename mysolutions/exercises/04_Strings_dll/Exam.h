#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API Exam :
	public GameWidget
{
public:
	Exam();
	~Exam();
	void Tick(double deltaTime);
	void Draw(RECT r);
	void ApplyBounds();
private:
	LimitedTextBox txtRes;
	Button btnAvg;
	double sum;
	int nb;
	double avg;
	bool avgDirty;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};

