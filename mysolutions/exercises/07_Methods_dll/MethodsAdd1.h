#pragma once
#include "ImprovedAbstractGame.h"

#include "MethodsApi.h"

class METHODSDLL_API MethodsAdd1 :
	public ImprovedAbstractGame
{
public:
	MethodsAdd1();
	virtual ~MethodsAdd1();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
};

