#pragma once

#include "TextBoxLimiter.h"

#include "GameWidget.h"

class DAEDLL_API TextBoxWidget : public GameWidget
{
public:
	TextBoxWidget(String text, POINT size = { -1, -1 });
	virtual ~TextBoxWidget();
	LimitedTextBox &GetTextBox();
private:
	LimitedTextBox m_textbox;
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
	POINT m_size;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
};

