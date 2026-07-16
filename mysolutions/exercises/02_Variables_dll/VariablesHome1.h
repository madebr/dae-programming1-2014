//-----------------------------------------------------------------
// Game File
// C++ Source - VariablesHome1.h - version v2_14 sept 2014 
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
// VariablesHome1 Class																
//-----------------------------------------------------------------
class VariablesHome1 : public AbstractGame
{
public:				
	//---------------------------
	// Constructor(s)
	//---------------------------
	VariablesHome1();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~VariablesHome1();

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
	VariablesHome1(const VariablesHome1& tRef);
	VariablesHome1& operator=(const VariablesHome1& tRef);
};
