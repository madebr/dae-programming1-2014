#pragma once
#include "GameWidget.h"

#include "ExploreApi.h"

#include <stdint.h>

class EXPLOREDLL_API AlphaDemonstration :
	public GameWidget
{
public:
	AlphaDemonstration();
	virtual ~AlphaDemonstration();
	virtual POINT Resizable() override;
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
};
