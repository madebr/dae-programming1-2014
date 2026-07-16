#pragma once
#include <ImprovedAbstractGame.h>

#include "SelectionsApi.h"

class SELECTIONSDLL_API SelectionsAdd1 :
	public ImprovedAbstractGame
{
public:
	SelectionsAdd1();
	~SelectionsAdd1();
	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

