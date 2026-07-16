#pragma once
#include "ImprovedAbstractGame.h"

#include "MethodsApi.h"

class METHODSDLL_API MethodsHome1 :
	public ImprovedAbstractGame
{
public:
	MethodsHome1();
	virtual ~MethodsHome1();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

