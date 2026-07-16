#pragma once
#include "ImprovedAbstractGame.h"

#include "MethodsApi.h"

class METHODSDLL_API MethodsLab1 :
	public ImprovedAbstractGame
{
public:
	MethodsLab1();
	virtual ~MethodsLab1();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

