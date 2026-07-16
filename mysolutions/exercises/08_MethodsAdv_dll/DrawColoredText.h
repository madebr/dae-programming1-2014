#pragma once
#include <GameWidget.h>

#include "MethodsAdvApi.h"

class METHODSADVDLL_API DrawColoredText :
	public GameWidget
{
public:
	DrawColoredText(String text, COLOR color, float fontSize = 30);
	virtual ~DrawColoredText();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
	void _DrawColoredText(const String &textRef, const COLOR &colorRef, int x, int y);
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	String m_text;
	COLOR m_color;
	Font m_fnt;
};
