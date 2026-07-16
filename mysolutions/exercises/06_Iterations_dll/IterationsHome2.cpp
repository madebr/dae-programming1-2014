#include "IterationsHome2.h"

#include "TxtWidget.h"

#include "SpinningLines.h"

IterationsHome2::IterationsHome2() : m_text(nullptr)
{
}

IterationsHome2::~IterationsHome2()
{
}

#define WIDTH  640
#define HEIGHT 480

void IterationsHome2::Initialize(GameSettings &gameSettings)
{
	this->EnableFps(true);
	gameSettings.SetWindowTitle(String("IterationsHome2 - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(WIDTH);
	gameSettings.SetWindowHeight(HEIGHT);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void IterationsHome2::Start()
{
	int border = 4;
	COLOR bg(WHITE);

	GameWidgetLayout *layout = new VGameWidgetLayout;
	layout->SetOuterBounds(POINT{ 0, 0 }, POINT{ WIDTH, HEIGHT });
	layout->SetBorder(0);

	layout->SetBorder(border);
	layout->SetInnerBorder(4);

	GameWidgetLayout *h = new HGameWidgetLayout;
	h->AppendGameWidget((m_sl[0] = new SpinningLines)->SetBackground(bg)->SetBorder(4));
	h->AppendGameWidget((m_sl[1] = new SpinningLines(BLACK, RED, YELLOW, GREEN))->SetBackground(bg)->SetBorder(4));
	layout->AppendGameWidget(h);

	auto *txt = new TxtWidget(String());
	txt->setOrientation(TxtWidget::LC);
	m_text = txt->getText();

	updateInfoString();

	layout->AppendGameWidget(txt);

	this->AppendGameWidget(layout);
}

void IterationsHome2::End()
{
}

void IterationsHome2::updateInfoString()
{
	*m_text = String("Distance: ")
		+ String(m_sl[0]->getStride())
		+ String(" (adjust using up/down arrow)\nSquare size: ")
		+ String(m_sl[0]->getSize())
		+ String(" (adjust using left/right arrow)");

}

void IterationsHome2::Tick(double deltaTime)
{
	auto *ge = GameEngine::GetSingleton();
	bool dirty = false;
	if (ge->IsKeyboardKeyDown(VK_UP))
	{
		for (auto sl : m_sl)
			sl->increaseStride(20 * deltaTime);
		dirty = true;
	}
	if (ge->IsKeyboardKeyDown(VK_DOWN))
	{
		for (auto sl : m_sl)
			sl->increaseStride(-20 * deltaTime);
		dirty = true;
	}
	if (ge->IsKeyboardKeyDown(VK_LEFT))
	{
		for (auto sl : m_sl)
			sl->increaseSize(-20 * deltaTime);
		dirty = true;
	}
	if (ge->IsKeyboardKeyDown(VK_RIGHT))
	{
		for (auto sl : m_sl)
			sl->increaseSize(20 * deltaTime);
		dirty = true;
	}
	if (dirty)
		updateInfoString();
}

void IterationsHome2::Draw(RECT rect)
{

}
