#pragma once

#include "GameEngine.h"

#include "GameWidget.h"

class DAEDLL_API ButtonWidget : public GameWidget
{
public:
	ButtonWidget(String text, POINT size = {-1, -1});
	virtual ~ButtonWidget();
	Button &GetButton();
private:
	Button m_button;
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
	POINT m_size;
	String m_text;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
};

