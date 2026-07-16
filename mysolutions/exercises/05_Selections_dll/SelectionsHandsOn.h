#pragma once

#include <GameEngine.h>
#include <ImprovedAbstractGame.h>

#include "SelectionsApi.h"

class SELECTIONSDLL_API SelectionsHandsOn :
	public ImprovedAbstractGame
{
public:				
	SelectionsHandsOn();
	virtual ~SelectionsHandsOn();

	void Initialize(GameSettings &gameSettings);
	void Start();				
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);

private:
	Button *m_BtnRandomPtr;
	int m_RandomNr;

	// Checking keyboard keys
	int m_KeyPressedCntr, m_KeyReleasedCntr;
	double m_KeyDownTime;
};
