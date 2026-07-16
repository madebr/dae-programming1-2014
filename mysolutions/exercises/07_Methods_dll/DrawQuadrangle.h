#pragma once
#include "GameWidget.h"

#include <array>

#include "MethodsApi.h"

class METHODSDLL_API DrawQuadrangle :
	public GameWidget
{
public:
	DrawQuadrangle(bool maximized = false);
	virtual ~DrawQuadrangle();
	void SetMouseButton(unsigned button);
	void SetColors(COLOR c1, COLOR c2);
	void SetRadius(unsigned r1, unsigned r2);
	void EnableDrawCircles(bool enable);
	void SetDepth(unsigned depth);
	void SetPointsToMax();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
	void DrawSubQuadrangle(std::array<POINT, 5> p, unsigned r);
protected:
	virtual POINT SizeHint(POINT sizehint) override;
private:
	unsigned m_button;
	unsigned m_depth;
	bool m_drawCircles;
	COLOR m_c1, m_c2;
	unsigned m_r1, m_r2;
	std::array<POINT, 4> m_p;
	unsigned char m_pi;
};
