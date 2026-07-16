#pragma once
#include "ImprovedAbstractGame.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API IterationsLab1 :
	public ImprovedAbstractGame
{
public:
	IterationsLab1();
	virtual ~IterationsLab1();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

