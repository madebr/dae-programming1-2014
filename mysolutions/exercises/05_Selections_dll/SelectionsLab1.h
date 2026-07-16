#pragma once

#include <GameEngine.h>
#include <ImprovedAbstractGame.h>

#include "SelectionsApi.h"

class SELECTIONSDLL_API SelectionsLab1 : public ImprovedAbstractGame
{
public:
	SelectionsLab1();
	virtual ~SelectionsLab1();

	void Initialize(GameSettings &gameSettings);
	void Start();				
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};
