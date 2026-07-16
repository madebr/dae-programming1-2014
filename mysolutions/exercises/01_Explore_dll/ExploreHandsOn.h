#pragma once
#include "ImprovedAbstractGame.h"

#include "ExploreApi.h"

class EXPLOREDLL_API ExploreHandsOn :
	public ImprovedAbstractGame
{
public:
	ExploreHandsOn();
	virtual ~ExploreHandsOn();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

