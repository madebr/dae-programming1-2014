#pragma once
#include "GameWidget.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API Spiral :
	public GameWidget
{
public:
	Spiral(unsigned steps, bool border, COLOR c);
	virtual ~Spiral();
	void set_steps(size_t nb);
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	unsigned m_steps;
	bool m_border;
	COLOR m_color;
};


#pragma warning(push)
#pragma warning(disable:4250)

#include "GameWidgetContainer.h"
#include "TextBoxLimiter.h"

class Spirals : public VGameWidgetLayout
{
public:
	Spirals(unsigned init = 8);
	void DoTick(double deltaTime) override;
private:
	LimitedTextBox *m_input;
	Spiral *m_spiral1;
	Spiral *m_spiral2;
};

#pragma warning(pop)
