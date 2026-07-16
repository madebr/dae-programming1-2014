#pragma once
#include <GameWidget.h>

#include "MethodsAdvApi.h"

class METHODSADVDLL_API FractalTree :
	public GameWidget
{
public:
	FractalTree(unsigned looptime = 8, float l0 = 100, float a0 = M_PI + M_PI_2, float abranch1 = M_PI_4, float abranch2 = -M_PI_4, float lbranch1 = 0.66, float lbranch2 = 0.75);
	virtual ~FractalTree();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
private:
	unsigned m_looptime;
	float m_l0, m_a0;
	float m_abranch1, m_abranch2;
	float m_abranch1max, m_abranch2max;
	float m_lbranch1, m_lbranch2;
	void DrawTree(int x, int y, float length, float angle);
	double m_time;
};
