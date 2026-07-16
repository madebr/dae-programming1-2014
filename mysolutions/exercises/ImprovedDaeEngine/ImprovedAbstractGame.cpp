#include "ImprovedAbstractGame.h"

#include "GameWidget.h"

ImprovedAbstractGame::ImprovedAbstractGame() :
container(), time1s(0), nb1s(0), avg1s(0), cmax1s(0), max1s(0), fps(false),
m_resizeToContent(false)
{
}

ImprovedAbstractGame::~ImprovedAbstractGame()
{
}

void ImprovedAbstractGame::GameInitialize(GameSettings &gamesettings)
{
	Initialize(gamesettings);
}

void ImprovedAbstractGame::GameTick(double deltaTime)
{
	auto *const ge = GameEngine::GetSingleton();

	if (fps)
	{
		cmax1s = std::max(cmax1s, deltaTime);
		time1s += deltaTime;
		nb1s++;
		if (time1s > 1) {
			max1s = 1000 * cmax1s;
			cmax1s = 0;
			avg1s = 1000. * time1s / nb1s;
			time1s -= 1;
			nb1s = 0;
		}
#if 1
		String suffix = String(" (now: ") + String(1000 * deltaTime, 3)
			+ String("ms, avg: ") + String(avg1s) + String("ms, max: ")
			+ String(max1s) + String("ms)");
		ge->SetTitleSuffix(suffix);
#endif
	}


	container.DoTick(deltaTime);
	Tick(deltaTime);
}

void ImprovedAbstractGame::GameStart()
{
	Start();

	container.CalculateBounds();

	POINT maxContent = container.getMaxBounds();
	
	auto *const ge = GameEngine::GetSingleton();

	if (m_resizeToContent)
		ge->Resize(maxContent.x, maxContent.y);

	if ((maxContent.x > ge->GetWidth()) || (maxContent.y > ge->GetHeight()))
	{
		ge->MessageBox(String("Window too small for content. Suggesting ") + String(static_cast<int>(maxContent.x)) + String("x") + String(static_cast<int>(maxContent.y)) + String("."));
		ge->Resize(maxContent.x, maxContent.y);
	}


}

void ImprovedAbstractGame::GameEnd()
{
	End();
}

void ImprovedAbstractGame::GamePaint(RECT rect)
{
	Draw(rect);
	container.DoPaint(rect);
	PostDraw(rect);

#if 0
	auto *const ge = GameEngine::GetSingleton();
	ge->SetColor(RED);
	ge->DrawString(String("#(Allocated Strings)=") + String(String::GetCounter()), 0, 0);
#endif
}

void ImprovedAbstractGame::PostDraw(RECT)
{
}

void ImprovedAbstractGame::EnableResizeToContent(bool enable)
{
	m_resizeToContent = enable;
}

void ImprovedAbstractGame::EnableFps(bool enable)
{
	if (!enable)
	{
		auto *const ge = GameEngine::GetSingleton();
		ge->SetTitleSuffix(String());
	}
	fps = enable;
}

ResizableVirtualGameWidget *ImprovedAbstractGame::AppendGameWidget(ResizableVirtualGameWidget *widget)
{
	return container.AppendGameWidget(widget);
}
