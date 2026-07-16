//-----------------------------------------------------------------
// Game File
// C++ Source - DAE_Exam.h - version v2_14 sept 2014 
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

#include "Resource.h"	
#include "GameEngine.h"
#include "AbstractGame.h"

#include "Eye.h"

#include <vector>

//-----------------------------------------------------------------
// DAE_Exam Class																
//-----------------------------------------------------------------
class DAE_Exam : public AbstractGame
{
public:				
	//---------------------------
	// Constructor(s)
	//---------------------------
	DAE_Exam();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~DAE_Exam();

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
	//Is the orange bar moving down?
	bool m_orangeBarDownMovement = true;
	//What is the position of the orange bar?
	double m_orangeBarPosition = 0;

	//Vector with all eyes
	std::vector<Eye *> m_eyes;
	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	DAE_Exam(const DAE_Exam& tRef);
	DAE_Exam& operator=(const DAE_Exam& tRef);
};
