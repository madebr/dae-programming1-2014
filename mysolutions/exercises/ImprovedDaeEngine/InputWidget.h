#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include <tuple>
#include <vector>

class DAEDLL_API InputWidget :
	public GameWidget
{
public:
	struct DAEDLL_API InputWidgetEntry
	{
		InputWidgetEntry(String text, LimitedTextBox *ltb, int maxLTBWidth);
		~InputWidgetEntry();
		String text;
		LimitedTextBox *ltb;
		int maxLTBWidth;
	};
	enum Centration{
		CENTER,
		LEFT,
		RIGHT
	};

	InputWidget(int maxInputWidth = -1);
	virtual ~InputWidget();
	void add_input(String text, LTBTxtType t, const String &initText = String(), const String &defaultText = String(), int maxLength = -1, int width = -1);
	void add_input(String text, LTBValType t, const String &initText = String(), const String &defaultText = String(), int max_length = -1, bool allowNegative = true, int width = -1);
	void add_input(String text, const String &initText = String(), const String &defaultText = String(), int width = -1);
	LimitedTextBox *getLTB(size_t index);
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
	
	void setCentration(Centration centration);

protected:
	void ApplyBounds() override;
	POINT SizeHint(POINT sizehint) override;
#pragma warning(push)
#pragma warning(disable:4251)
	std::vector<InputWidgetEntry> m_inputs;
#pragma warning(pop)
	int m_draw_column2;
	int m_maxInputWidth;
	POINT m_textDrawPosition;
	Centration m_centration;
};
