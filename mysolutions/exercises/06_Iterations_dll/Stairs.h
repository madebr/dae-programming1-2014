#pragma once
#include "GameWidget.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API Stair :
	public GameWidget
{
public:
	Stair(size_t steps, COLOR c1, COLOR c2);
	virtual ~Stair();
	void set_steps(size_t nb);
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	size_t m_steps;
	COLOR m_c1, m_c2;
};

class Pyramid :
	public GameWidget
{
public:
	Pyramid(size_t steps, COLOR c1, COLOR c2);
	virtual ~Pyramid();
	void set_steps(size_t nb);
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	size_t m_steps;
	COLOR m_c1, m_c2;
};


#pragma warning(push)
#pragma warning(disable:4250)

#include "GameWidgetContainer.h"
#include "TextBoxLimiter.h"

class Stairs : public VGameWidgetLayout
{
public:
	Stairs(unsigned init = 8);
	void DoTick(double deltaTime) override;
private:
	LimitedTextBox *m_input;
	Stair *m_stair;
	Pyramid *m_pyramid;
};

#pragma warning(pop)
