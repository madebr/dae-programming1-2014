#pragma once
#include "GameWidget.h"

#include "MethodsApi.h"

class METHODSDLL_API DrawSquares :
	public GameWidget
{
public:
	DrawSquares(unsigned outerSize, unsigned nr);
	virtual ~DrawSquares();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	unsigned m_OuterSize, m_nr;
};
