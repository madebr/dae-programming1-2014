#pragma once
#include "ImprovedAbstractGame.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API IterationsHome1 :
	public ImprovedAbstractGame
{
public:
	IterationsHome1();
	virtual ~IterationsHome1();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};
