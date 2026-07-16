//-----------------------------------------------------------------
// Game File
// C++ Source - VariablesAdd2.h - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Student data
// Name:
// Group:
//-----------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------

#include "EngineResource.h"	
#include "GameEngine.h"
#include "AbstractGame.h"

//-----------------------------------------------------------------
// VariablesAdd2 Class																
//-----------------------------------------------------------------
class VariablesAdd2 : public AbstractGame
{
public:
	//---------------------------
	// Constructor(s)
	//---------------------------
	VariablesAdd2();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~VariablesAdd2();

	//---------------------------
	// General Methods
	//---------------------------

	void GameInitialize(GameSettings &gameSettings);
	void GameStart();
	void GameEnd();
	void GameTick(double deltaTime);
	void GamePaint(RECT rect);


	// -------------------------
	// Member functions
	// -------------------------

private:
	// -------------------------
	// Member functions
	// -------------------------
	void PaintXgram(GameEngine *ge, DOUBLE2 center, unsigned nb, float radius, float angle, float drawBg);
	void PaintColorCircle(GameEngine *, DOUBLE2, float, unsigned, float);

	// -------------------------
	// Datamembers
	// -------------------------
	float m_Angle;
	unsigned m_N;

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	VariablesAdd2(const VariablesAdd2& tRef);
	VariablesAdd2& operator=(const VariablesAdd2& tRef);

};