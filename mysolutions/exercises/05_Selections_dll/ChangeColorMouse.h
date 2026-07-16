#pragma once
#include "GameWidget.h"

#include "SelectionsApi.h"

class SELECTIONSDLL_API ChangeColorMouse :
	public GameWidget
{
public:
	ChangeColorMouse();
	~ChangeColorMouse();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	COLOR color;
};

