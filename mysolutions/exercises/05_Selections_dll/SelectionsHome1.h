#pragma once
#include "ImprovedAbstractGame.h"
#include "SelectionsApi.h"

class SELECTIONSDLL_API SelectionsHome1 :
	public ImprovedAbstractGame
{
public:
	SelectionsHome1();
	~SelectionsHome1();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

