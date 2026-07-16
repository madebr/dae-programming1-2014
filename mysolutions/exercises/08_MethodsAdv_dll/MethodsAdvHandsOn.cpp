#include "MethodsAdvHandsOn.h"

MethodsAdvHandsOn::MethodsAdvHandsOn()
{
}

MethodsAdvHandsOn::~MethodsAdvHandsOn()
{
}

#define WIDTH  210
#define HEIGHT 150

void MethodsAdvHandsOn::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("MethodsAdvHandsOn - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void MethodsAdvHandsOn::Start()
{
	COLOR bg{ WHITE };

	GameWidgetLayout *layout = new VGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(5);

	layout->SetInnerBorder(5);

	auto tip = GameWidget::GetSizingTip();

	POINT elementSize{200, tip.txtHeight };

	m_txt[0] = new TextBoxWidget(String("First"), elementSize);
	m_txt[1] = new TextBoxWidget(String(" Second"), elementSize);
	m_txt[2] = new TextBoxWidget(String("  Third"), elementSize);

	m_btn[0] = new ButtonWidget(String("Swap"), elementSize);
	m_btn[1] = new ButtonWidget(String("Remove leading spaces"), elementSize);

	for (auto e : m_txt)
		layout->AppendGameWidget(e);

	for (auto e : m_btn)
		layout->AppendGameWidget(e);

	this->AppendGameWidget(layout);
}

void MethodsAdvHandsOn::End()
{

}

void MethodsAdvHandsOn::Swap(TextBoxWidget *txt1, TextBoxWidget *txt2)
{
	auto s1 = txt1->GetTextBox().GetText();
	txt1->GetTextBox().SetText(txt2->GetTextBox().GetText());
	txt2->GetTextBox().SetText(s1);
}

void MethodsAdvHandsOn::Trim(TextBoxWidget *txt)
{
	auto s = txt->GetTextBox().GetText();
	s .Trim();
	txt->GetTextBox().SetText(s);
}

void MethodsAdvHandsOn::Tick(double deltaTime)
{
	if (m_btn[0]->GetButton().IsPressed())
		for (unsigned i = m_txt.size() - 1, in = i - 1; i > 0; i=in, --in)
			this->Swap(m_txt[i], m_txt[in]);

	if (m_btn[1]->GetButton().IsPressed())
		for (auto e : m_txt)
			Trim(e);
}

void MethodsAdvHandsOn::Draw(RECT rect)
{
	auto *ge = GameEngine::GetSingleton();
}
