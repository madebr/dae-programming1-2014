#pragma once
#include "ImprovedAbstractGame.h"

class All :
	public ImprovedAbstractGame
{
public:
	All();
	virtual ~All();

	virtual void Initialize(GameSettings &gameSettings) override;
	virtual void Start() override;
	virtual void End() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT rect) override;
	void StartDll(String dll);
};