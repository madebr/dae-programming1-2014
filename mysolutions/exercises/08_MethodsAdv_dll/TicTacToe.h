#pragma once
#include <GameWidget.h>

#include "MethodsAdvApi.h"

#include <array>

class METHODSADVDLL_API TicTacToe :
	public GameWidget
{
	typedef std::array<TextBox *, 3> column_t;
public:
	TicTacToe();
	virtual ~TicTacToe();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
	void DisableAll();
	void ClearEnableAll();
	std::array<column_t, 3> m_field;
	Button m_button;
	void CheckOxO(TextBox *txt1, TextBox *txt2, TextBox *txt3);
};
