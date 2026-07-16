#pragma once
#include "GameWidget.h"

#include "MethodsApi.h"

class METHODSDLL_API DrawDotGrid :
	public GameWidget
{
public:
	DrawDotGrid(unsigned cols, unsigned rows, unsigned gap, unsigned radius, COLOR c);
	virtual ~DrawDotGrid();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	unsigned m_cols, m_rows, m_gap, m_radius;
	COLOR m_color;
};
