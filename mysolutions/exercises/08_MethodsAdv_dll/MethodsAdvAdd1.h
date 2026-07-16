#pragma once
#include "ImprovedAbstractGame.h"

#include "MethodsAdvApi.h"

class METHODSADVDLL_API MethodsAdvAdd1 :
	public ImprovedAbstractGame
{
public:
	MethodsAdvAdd1();
	virtual ~MethodsAdvAdd1();

	virtual void Initialize(GameSettings &gameSettings) override;
	virtual void Start() override;
	virtual void End() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT rect) override;
};

