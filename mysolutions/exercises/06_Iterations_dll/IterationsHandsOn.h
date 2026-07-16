#pragma once

#include "ImprovedAbstractGame.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API IterationsHandsOn :
	public ImprovedAbstractGame
{
public:
	IterationsHandsOn();
	virtual ~IterationsHandsOn();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
private:
	TextBox m_TxtRandNrStat;
	int m_NrOfRandCalls;
	bool m_PaintRandStatics; // true when the counterneeds to be painted

	Button m_BtnNextLetter;
	TCHAR m_AbcLetter;
};

