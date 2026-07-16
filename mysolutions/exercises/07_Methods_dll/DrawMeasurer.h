#pragma once
#include "GameWidget.h"

#include <array>

#include "MethodsApi.h"

class METHODSDLL_API DrawMeasurer :
	public GameWidget
{
public:
	DrawMeasurer();
	virtual ~DrawMeasurer();
	void SetMouseButton(unsigned button);
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
private:
	unsigned m_button;
	unsigned m_r;
	COLOR m_c;
	std::array<POINT, 2> m_p;
	unsigned char m_pi;
	unsigned m_l;
};
