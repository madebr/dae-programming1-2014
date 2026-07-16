#pragma once
#include "GameWidget.h"

#include "ExploreApi.h"

class EXPLOREDLL_API House :
	public GameWidget
{
public:
	House();
	virtual ~House();
	virtual POINT Resizable() override;
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
};
