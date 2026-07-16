#pragma once
#include "InputWidget.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API WheelOfFortune :
	public InputWidget
{
public:
	WheelOfFortune();
	virtual ~WheelOfFortune();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	static String pickSolution();
	static String scrambleString(String stringToScramble);
	String unscrambleCharacter(String scrambledString, TCHAR c, bool *found) const;
protected:
	String m_solution;
};
