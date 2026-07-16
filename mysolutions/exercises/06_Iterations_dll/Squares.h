#pragma once
#include "GameWidget.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API Square :
	public GameWidget
{
public:
	Square(unsigned nb);
	Square(unsigned nb, COLOR c1, COLOR c2);
	virtual ~Square();
	void setNb(unsigned nb);
private:
	void initSize();
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	unsigned m_nb, m_smallest, m_step;
	COLOR m_c1, m_c2;
	bool m_border;
};

#pragma warning(push)
#pragma warning(disable:4250)

#include "GameWidgetContainer.h"
#include "TextBoxLimiter.h"
class Squares : public VGameWidgetLayout
{
public:
	Squares(unsigned nb = 8);
	void DoTick(double deltaTime) override;
private:
	LimitedTextBox *m_input;
	Square *m_square1;
	Square *m_square2;
};

#pragma warning(pop)
