#pragma once
#include "ImprovedAbstractGame.h"

#include "MethodsApi.h"

class METHODSDLL_API MethodsHome2 :
	public ImprovedAbstractGame
{
public:
	MethodsHome2();
	virtual ~MethodsHome2();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

