#pragma once
#include "GameWidget.h"

class RandomEllipses :
	public GameWidget
{
public:
	RandomEllipses(unsigned nb = 50);
	virtual ~RandomEllipses();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
private:
	unsigned m_nb;
};
