#pragma once
#include "ImprovedAbstractGame.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API IterationsAdd1 :
	public ImprovedAbstractGame
{
public:
	IterationsAdd1();
	virtual ~IterationsAdd1();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

