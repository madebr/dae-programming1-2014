#pragma once
#include "GameWidget.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API SpinningLines :
	public GameWidget
{
public:
	SpinningLines(COLOR c0 = BLACK, COLOR c1 = BLACK,  COLOR c2 = BLACK, COLOR c3 = BLACK);
	virtual ~SpinningLines();

	void increaseSize(double increment);
	void increaseStride(double increment);

	double getSize() const;
	double getStride() const;
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
private:
	double m_stride;
	double m_size;
	COLOR m_color[4];
};
