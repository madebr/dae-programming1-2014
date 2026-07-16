#pragma once
#include "GameWidget.h"

#include "MethodsApi.h"

class METHODSDLL_API DrawThreeTriangles :
	public GameWidget
{
public:
	DrawThreeTriangles(unsigned radius);
	virtual ~DrawThreeTriangles();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	unsigned m_radius;
	void DrawTriangle(POINT center, unsigned angle);
};
