#pragma once

#include "GameEngine.h"

enum class LTBTxtType : UINT32 {
	LIMITLENGTH, LIMITALPHA, LIMITALPHANUM,
};

enum class LTBValType : UINT32 {
	LIMITINTEGER, LIMITDOUBLE,
};

class DAEDLL_API LimitedTextBox : public TextBox {
public:
	LimitedTextBox(LTBTxtType t, const String &initText = String(""), const String &defaultText = String(""), int maxLength = -1);
	LimitedTextBox(LTBValType t, const String &initText = String(""), const String &defaultText = String(""), int maxLength = -1, bool allowNegative = true);
	virtual ~LimitedTextBox();
private:
	//LimitedTextBox(UINT32 flags, int maxLength, const String &defaultText);
public:
	virtual void HandleKeyInput(TCHAR t) override;
	virtual void SetBounds(int left, int top, int width, int height) override;
	virtual void SetText(const String &text) override;
	virtual String GetText() const override;
private:
	int m_MaxLength;
	String m_initText;
	String m_DefaultText;
	UINT32 m_Flags;
	COLOR m_StashedColor;
	bool m_DefTextShowing;
	void StashForeColor();
	void RestoreForeColor();
	void switchDefaultTextMode();
	void switchInputTextMode();
};
