#pragma once
#include "ImprovedAbstractGame.h"

#include "MethodsAdvApi.h"

class METHODSADVDLL_API MethodsAdvHome1 :
	public ImprovedAbstractGame
{
public:
	MethodsAdvHome1();
	virtual ~MethodsAdvHome1();

	virtual void Initialize(GameSettings &gameSettings) override;
	virtual void Start() override;
	virtual void End() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT rect) override;
};

