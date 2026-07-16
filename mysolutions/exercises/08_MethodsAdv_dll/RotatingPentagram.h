#pragma once
#include <GameWidget.h>

#include "MethodsAdvApi.h"

class METHODSADVDLL_API RotatingPentagram :
	public GameWidget
{
public:
	RotatingPentagram(unsigned nb, float radius, float omega, COLOR color);
	virtual ~RotatingPentagram();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
private:
	void PaintXgram(unsigned nb, float angle) const;
	unsigned m_nb;
	float m_radius;
	COLOR m_color;
	const float m_omega;
	float m_angle;
};
