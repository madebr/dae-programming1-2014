#pragma once

#include "GameWidget.h"

#include "ImprovedDaeEngine.h"

class DAEDLL_API StretchWidget :
	public GameWidget
{
public:
	StretchWidget();
	virtual ~StretchWidget();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
};
