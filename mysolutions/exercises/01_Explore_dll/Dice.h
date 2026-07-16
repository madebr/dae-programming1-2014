#pragma once
#include "GameWidget.h"

#include "ExploreApi.h"

#include <stdint.h>

class EXPLOREDLL_API Dice :
	public GameWidget
{
public:
	Dice();
	virtual ~Dice();
	virtual POINT Resizable() override;
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
};
