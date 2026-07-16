#pragma once
#include "GameWidget.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API WordReverse :
	public GameWidget
{
public:
	WordReverse();
	virtual ~WordReverse();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	String m_reversedString;
	TextBox m_input;
};
