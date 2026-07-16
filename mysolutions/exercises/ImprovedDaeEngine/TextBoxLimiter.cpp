#include "TextBoxLimiter.h"

enum {
	ALLOWNUM = 0x1,
	ALLOWALPHA = 0x2,
	ALLOWOTHER = 0x4,
	ONEDOT = 0x8,
	ALLOWNEGATIVE = 0x10,
};

#define DEFAULTTEXTCOLOR COLOR{127, 127, 127}

LimitedTextBox::LimitedTextBox(LTBTxtType t, const String &initText, const String &defaultText, int maxLength) :
TextBox(),
m_MaxLength(maxLength),
m_initText(initText),
m_DefaultText(defaultText),
m_Flags(0),
m_DefTextShowing(false)
{
	m_Flags = 0;
	switch (t)
	{
	case LTBTxtType::LIMITLENGTH: m_Flags = ALLOWNUM | ALLOWALPHA | ALLOWOTHER | ALLOWNEGATIVE; break;
	case LTBTxtType::LIMITALPHA: m_Flags = ALLOWALPHA; break;
	case LTBTxtType::LIMITALPHANUM: m_Flags = ALLOWALPHA | ALLOWNUM; break;
	}
}

LimitedTextBox::LimitedTextBox(LTBValType t, const String &initText, const String &defaultText, int maxLength, bool allowNegative) :
TextBox(),
m_MaxLength(maxLength),
m_initText(initText),
m_DefaultText(defaultText),
m_Flags(0),
m_DefTextShowing(false)
{
	m_Flags = 0;
	switch (t)
	{
	case LTBValType::LIMITINTEGER: m_Flags = ALLOWNUM; break;
	case LTBValType::LIMITDOUBLE: m_Flags = ALLOWNUM | ONEDOT; break;
	}
	m_Flags |= allowNegative ? ALLOWNEGATIVE : 0;
}

LimitedTextBox::~LimitedTextBox()
{
}

void LimitedTextBox::SetBounds(int left, int top, int width, int height)
{
	TextBox::SetBounds(left, top, width, height);
	if (m_initText.Length())
		TextBox::SetText(m_initText);
	else
		switchDefaultTextMode();
}

void LimitedTextBox::SetText(const String &text)
{
	if (text.Length())
	{
		switchInputTextMode();
		TextBox::SetText(text);
		m_DefTextShowing = false;
	}
	else
	{
		switchDefaultTextMode();
	}
}

String LimitedTextBox::GetText() const
{
	if (m_DefTextShowing)
		return String();
	return TextBox::GetText();
}

#if 0
LimitedTextBox::LimitedTextBox(UINT32 flags, int maxLength, const String &defaultText) : TextBox(), m_Flags(flags), m_MaxLength(maxLength), m_DefTextShowing(false), m_DefaultText(defaultText)
{
	if (flags & DEFAULTTEXT)
	{
		m_Text = defaultText;
		m_DefTextShowing = true;
	}
}
#endif

void LimitedTextBox::HandleKeyInput(TCHAR t)
{
	//UINT32 truncateLength = -1;
	do
	{
		if (!m_bArmed)
			break;

		if (m_DefTextShowing) {
			switchInputTextMode();
			TextBox::SetText(String());
		}

		bool isA = (isalpha(t) != 0) || t == ' ';
		if ((!(m_Flags & ALLOWALPHA)) && isA)
			break;

		bool isD = isdigit(t) != 0;
		if ((!(m_Flags & ALLOWNUM)) && isD)
			break;

		bool breakLoop = false;
		switch (t)
		{
		case '-':
			if ((!(m_Flags & ALLOWNEGATIVE)) || (m_Text.Length() != 0))
				breakLoop = true;
			break;
		case '.':
			if ((!(m_Flags & ONEDOT)) || (m_Text.Find('.') > -1))
				breakLoop = true;
			break;
		default:
			if ((!(m_Flags & ALLOWOTHER)) && isprint(t) && (!isA) && (!isD))
				breakLoop = true;
			break;
		}
		if (breakLoop)
			break;

		TextBox::HandleKeyInput(t);
	} while (0);

	if (m_bArmed)
	{
		if ((m_MaxLength > 0) && (m_Text.Length() > static_cast<unsigned>(m_MaxLength))) {
			m_Text = m_Text.SubStr(0, m_MaxLength);
		}

		if (m_Text.Length() == 0)
		{
			switchDefaultTextMode();
		}
	}
}

void LimitedTextBox::switchDefaultTextMode()
{
	if (!m_DefTextShowing)
	{
		StashForeColor();
		TextBox::SetText(m_DefaultText);
		m_DefTextShowing = true;
	}
}

void LimitedTextBox::switchInputTextMode()
{
	if (m_DefTextShowing)
	{
		m_DefTextShowing = false;
		RestoreForeColor();
	}
}

void LimitedTextBox::StashForeColor()
{
	m_StashedColor = m_ForeColor;
	m_ForeColor = DEFAULTTEXTCOLOR;
}

void LimitedTextBox::RestoreForeColor()
{
	m_ForeColor = m_StashedColor;
}
