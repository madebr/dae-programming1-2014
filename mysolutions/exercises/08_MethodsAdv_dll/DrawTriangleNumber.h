#pragma once
#include <GameWidget.h>

#include "MethodsAdvApi.h"

class METHODSADVDLL_API DrawTriangleNumber:
	public GameWidget
{
public:
	DrawTriangleNumber(unsigned min = 3, unsigned max = 15, unsigned char radius = 6);
	virtual ~DrawTriangleNumber();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
	void _DrawTriangleNumber(unsigned nr, unsigned x, unsigned y);
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	unsigned m_min, m_max;
	unsigned char m_radius;
	unsigned m_nb;
	Button m_btn;
};
