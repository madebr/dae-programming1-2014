#pragma once
#include <GameWidget.h>

#include "MethodsAdvApi.h"

class METHODSADVDLL_API Sierpinski :
	public GameWidget
{
public:
	Sierpinski();
	virtual ~Sierpinski();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
	void DrawTriangle(const POINT &leftRef, const POINT &centerRef, const POINT &rightRef);
	unsigned m_counter;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
};
