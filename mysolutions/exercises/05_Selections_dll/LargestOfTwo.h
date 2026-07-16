#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "SelectionsApi.h"

class SELECTIONSDLL_API LargestOfTwo :
	public GameWidget
{
public:
	LargestOfTwo();
	virtual ~LargestOfTwo();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
private:
#pragma warning(push)
#pragma warning(disable:4251)
	LimitedTextBox txtBox1;
	LimitedTextBox txtBox2;
	Button btnLargest;
	Button btnRandomize;
#pragma warning(pop)

	void Randomize();
};
