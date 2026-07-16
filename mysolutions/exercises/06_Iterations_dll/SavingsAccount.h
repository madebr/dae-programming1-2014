#pragma once
#include "GameWidget.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API SavingsAccount :
	public GameWidget
{
public:
	SavingsAccount(int initial, int interest, int years);
	virtual ~SavingsAccount();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	unsigned m_initial, m_years;
	unsigned m_interest;
};
