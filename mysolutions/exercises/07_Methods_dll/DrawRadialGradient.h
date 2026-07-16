#pragma once
#include "GameWidget.h"

#include "MethodsApi.h"

class METHODSDLL_API DrawRadialGradient :
	public GameWidget
{
public:
	DrawRadialGradient(unsigned radius, COLOR c1, COLOR c2);
	virtual ~DrawRadialGradient();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	unsigned m_radius;
	COLOR m_c1, m_c2;
};
