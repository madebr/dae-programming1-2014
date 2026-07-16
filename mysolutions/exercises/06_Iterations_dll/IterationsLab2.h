#pragma once
#include "ImprovedAbstractGame.h"
class IterationsLab2 :
	public ImprovedAbstractGame
{
public:
	IterationsLab2();
	virtual ~IterationsLab2();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

