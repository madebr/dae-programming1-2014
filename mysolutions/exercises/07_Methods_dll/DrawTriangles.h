#pragma once
#include "GameWidget.h"

#include "MethodsApi.h"

class METHODSDLL_API DrawTriangles :
	public GameWidget
{
public:
	DrawTriangles(unsigned width, unsigned height, unsigned nr);
	virtual ~DrawTriangles();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	unsigned m_width, m_height, m_nr;
	void DrawTriangle(unsigned x, unsigned y,
		unsigned width, unsigned height);
};
