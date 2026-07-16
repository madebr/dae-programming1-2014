#pragma once
#include "GameWidget.h"

#include "MethodsApi.h"

class METHODSDLL_API DrawLinearGradient :
	public GameWidget
{
public:
	DrawLinearGradient(unsigned wx, unsigned wy, COLOR c1, COLOR c2);
	virtual ~DrawLinearGradient();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	POINT m_size;
	COLOR m_c1, m_c2;
};
