#pragma once
#include "GameWidget.h"

#include "SelectionsApi.h"

class SELECTIONSDLL_API MovingImages :
	public GameWidget
{
public:
	MovingImages();
	~MovingImages();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	int posPress;
	int posRelease;
	int posDown;
	double timeDown;
#pragma warning(push)
#pragma warning(disable:4251)
	Bitmap bmpPress;
	Bitmap bmpRelease;
	Bitmap bmpDown;
#pragma warning(pop)
};

