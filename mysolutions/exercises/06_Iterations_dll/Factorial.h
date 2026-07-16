#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API Factorial :
	public GameWidget
{
public:
	Factorial();
	virtual ~Factorial();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	LimitedTextBox m_input;
	String m_result;
};
