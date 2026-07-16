#pragma once
#include "ImprovedDaeEngine.h"

#include "AbstractGame.h"
#include "GameWidgetContainer.h"

class GameWidget;

class DAEDLL_API ImprovedAbstractGame :
	public AbstractGame
{
public:
	ImprovedAbstractGame();

	virtual ~ImprovedAbstractGame();

	void GameInitialize(GameSettings &engineSettings);
	void GameStart();
	void GameTick(double deltaTime);
	void GamePaint(RECT rect);
	void GameEnd(void);

	virtual void Initialize(GameSettings &gameSettings) = 0;
	virtual void Start() = 0;
	virtual void Tick(double deltaTime) = 0;
	virtual void Draw(RECT rect) = 0;
	virtual void PostDraw(RECT rect);
	virtual void End() = 0;

	void EnableFps(bool fp);

protected:
	ResizableVirtualGameWidget *AppendGameWidget(ResizableVirtualGameWidget *widet);
	void EnableResizeToContent(bool enable);
private:
	GameWidgetContainer container;
	ImprovedAbstractGame(const ImprovedAbstractGame& tRef) = delete;
	ImprovedAbstractGame &operator=(const ImprovedAbstractGame& tRef) = delete;

	bool fps;
	double time1s, avg1s, cmax1s, max1s;
	unsigned nb1s;
	bool m_resizeToContent;
};
