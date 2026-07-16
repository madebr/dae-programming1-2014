//-----------------------------------------------------------------
// Game File
// C++ Source - VariablesAdd1.h - version v2_14 sept 2014 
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
// VariablesAdd1 Class																
//-----------------------------------------------------------------
class VariablesAdd1 : public AbstractGame
{
public:				
	//---------------------------
	// Constructor(s)
	//---------------------------
	VariablesAdd1();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~VariablesAdd1();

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

	// -------------------------
	// Datamembers
	// -------------------------
	unsigned m_Length;
	float m_Angle;

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	VariablesAdd1(const VariablesAdd1& tRef);
	VariablesAdd1& operator=(const VariablesAdd1& tRef);
};
