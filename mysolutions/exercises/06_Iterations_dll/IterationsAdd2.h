#pragma once
#include "ImprovedAbstractGame.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API IterationsAdd2 :
	public ImprovedAbstractGame
{
public:
	IterationsAdd2();
	virtual ~IterationsAdd2();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

