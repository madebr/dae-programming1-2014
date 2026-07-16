#pragma once
#include "ImprovedAbstractGame.h"

#include "MethodsApi.h"

class METHODSDLL_API MethodsAdd2 :
	public ImprovedAbstractGame
{
public:
	MethodsAdd2();
	virtual ~MethodsAdd2();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

