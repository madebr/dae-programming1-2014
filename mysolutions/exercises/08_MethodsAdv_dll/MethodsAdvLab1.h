#pragma once
#include "ImprovedAbstractGame.h"

#include <array>

#include "MethodsAdvApi.h"

#include <TextBoxWidget.h>
#include <ButtonWidget.h>

class METHODSADVDLL_API MethodsAdvLab1 :
	public ImprovedAbstractGame
{
public:
	MethodsAdvLab1();
	virtual ~MethodsAdvLab1();

	virtual void Initialize(GameSettings &gameSettings) override;
	virtual void Start() override;
	virtual void End() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT rect) override;
};

