#pragma once
#include "InputWidget.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API SumOfNumbers :
	public InputWidget
{
public:
	SumOfNumbers();
	virtual ~SumOfNumbers();
private:
	void Tick(double deltaTime) override;
};
