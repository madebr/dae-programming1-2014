#include "InputWidget.h"

InputWidget::InputWidgetEntry::InputWidgetEntry(String text, LimitedTextBox *ltb, int maxLTBWidth) :
text(text), ltb(ltb), maxLTBWidth(maxLTBWidth)
{

}

InputWidget::InputWidgetEntry::~InputWidgetEntry()
{
}

InputWidget::InputWidget(int maxInputWidth) :
m_inputs(),
m_draw_column2(0),
m_maxInputWidth(maxInputWidth),
m_textDrawPosition(POINT{ 0, 0 }),
m_centration(LEFT)
{
}

InputWidget::~InputWidget()
{
	for (auto e : m_inputs)
		delete e.ltb;
}

void InputWidget::add_input(String text, LTBTxtType t, const String &initText, const String &defaultText, int maxLength, int width)
{
	auto *txt = new LimitedTextBox(t, initText, defaultText, maxLength);
	m_inputs.push_back(InputWidgetEntry{ text, 0, width });
	m_inputs.rbegin()->ltb = txt;
	//m_inputs.push_back(InputWidgetEntry{ text, txt, width });
}

void InputWidget::add_input(String text, LTBValType t, const String &initText, const String &defaultText, int max_length, bool allowNegative, int width)
{
	auto *txt = new LimitedTextBox(t, initText, defaultText, max_length, allowNegative);
	txt->SetText(initText);
	m_inputs.push_back(InputWidgetEntry{ text, 0, width });
	m_inputs.rbegin()->ltb = txt;
	//m_inputs.push_back(InputWidgetEntry{ text, 0, width });
}

void InputWidget::add_input(String text, const String &initText, const String &defaultText, int width)
{
	InputWidget::add_input(text, LTBTxtType::LIMITLENGTH, initText, defaultText, -1);
}

LimitedTextBox *InputWidget::getLTB(size_t index)
{
	return m_inputs[index].ltb;
}

void InputWidget::setCentration(InputWidget::Centration centration)
{
	m_centration = centration;
}

void InputWidget::ApplyBounds()
{
	auto tip = GetSizingTip();

	POINT col1Size{ 0, 0 };

	for (auto tt : m_inputs)
	{
		auto txt = tt.text;
		POINT txtSize = txt.DrawSize();
		col1Size.x = std::max(txtSize.x, col1Size.x);
		col1Size.y += txtSize.y + 2 * tip.spacing;
	}

	int col2_x = col1Size.x + tip.spacing;

	int maxCol2Width = 0;
	for (auto tt : m_inputs)
	{
		int col2Width = tt.maxLTBWidth < 0 ? (m_maxInputWidth < 0 ? GetInnerBoundsWidth() - col2_x : m_maxInputWidth) : tt.maxLTBWidth;
		maxCol2Width = std::max(maxCol2Width, col2Width);
	}

	int maxWidth = col1Size.x + tip.spacing + maxCol2Width;

	switch (m_centration)
	{
	case LEFT:
		m_textDrawPosition.x = innerbounds.left; break;
	case RIGHT:
		m_textDrawPosition.x = innerbounds.right - (maxWidth);
	case CENTER:
	default:
		m_textDrawPosition.x = innerbounds.left + (GetInnerBoundsWidth() - maxWidth) / 2;
	}

	int col2begin_x = m_textDrawPosition.x + col1Size.x + tip.spacing;

	int y = 0;

	m_textDrawPosition.y = innerbounds.top;

	for (auto tt : m_inputs)
	{
		auto txt = tt.text;
		auto *input = tt.ltb;
		POINT txtSize = txt.DrawSize();
		
		int width = tt.maxLTBWidth < 0 ? (m_maxInputWidth < 0 ? innerbounds.right - col2begin_x : m_maxInputWidth) : tt.maxLTBWidth;

		input->SetBounds(col2begin_x, m_textDrawPosition.y + y, width, tip.txtHeight);
		y += std::max(static_cast<int>(txtSize.y), tip.txtHeight) + tip.spacing;
	}
}

void InputWidget::Tick(double deltaTime)
{
}

void InputWidget::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	int x = m_textDrawPosition.x, y = m_textDrawPosition.y + tip.spacing;
	for (auto tt : m_inputs)
	{
		auto txt = tt.text;
		POINT txtSize = txt.DrawSize();

		ge->DrawString(txt, x, y);
		y += std::max(static_cast<int>(txtSize.y), tip.txtHeight) + tip.spacing;
	}
}

#define DEFAULT_INPUTWIDTH 50

POINT InputWidget::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	POINT col1Size{ 0, 0 };
	int maxCol2_y = 0;
	for (auto tt : m_inputs)
	{
		auto txt = tt.text;
		POINT txtSize = txt.DrawSize();
		col1Size.x = std::max(txtSize.x, col1Size.x);
		col1Size.y += txtSize.y + 2 * tip.spacing;
		int width = tt.maxLTBWidth < 0 ? (m_maxInputWidth < 0 ? DEFAULT_INPUTWIDTH : m_maxInputWidth) : tt.maxLTBWidth;
		maxCol2_y = std::max(maxCol2_y, width);
	}
	if (m_inputs.size())
		col1Size.y -= tip.spacing;

	POINT col2Size{ maxCol2_y, col1Size.y };

	res.x += col1Size.x + col2Size.x + tip.spacing;
	res.x = std::max(res.x, sizehint.x);

	res.y += col1Size.y;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
