//-----------------------------------------------------------------
// Game File
// C++ Source - VariablesAdd3.h - version v2_14 sept 2014 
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
// VariablesAdd3 Class																
//-----------------------------------------------------------------
class VariablesAdd3 : public AbstractGame
{
public:				
	//---------------------------
	// Constructor(s)
	//---------------------------
	VariablesAdd3();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~VariablesAdd3();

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
	double m_Time;
	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	VariablesAdd3(const VariablesAdd3& tRef);
	VariablesAdd3& operator=(const VariablesAdd3& tRef);
};
