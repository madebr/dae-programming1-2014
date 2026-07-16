#pragma once
#include <GameWidget.h>

#include "MethodsAdvApi.h"

#include <array>

class METHODSADVDLL_API DebugMaxTextBox :
	public GameWidget
{
public:
	DebugMaxTextBox();
	virtual ~DebugMaxTextBox();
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
	std::array<TextBox *, 3> m_txt;
#pragma warning(push)
	Button m_btn;
};
