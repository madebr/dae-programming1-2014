#pragma once
#include <GameWidget.h>

#include "MethodsAdvApi.h"

#include <TextBoxLimiter.h>

class METHODSADVDLL_API MaxTextBox :
	public GameWidget
{
public:
	MaxTextBox(unsigned nb);
	virtual ~MaxTextBox();
	static TextBox *GetMax(TextBox *first, TextBox *second);
	static int GetRandomNumber(int min, int max);
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
#pragma warning(push)
#pragma warning(disable:4251)
	std::vector <LimitedTextBox *> m_txt;
#pragma warning(push)
	Button m_btn;
};
