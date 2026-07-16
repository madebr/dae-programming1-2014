//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsAdd1.h - version v2_14 sept 2014 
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

#include "ObjectsResource.h"
#include "GameEngine.h"
#include "AbstractGame.h"

#include "Control.h"

//-----------------------------------------------------------------
// ObjectsAdd1 Class																
//-----------------------------------------------------------------
#include "ObjectsApi.h"

class OBJECTSDLL_API ObjectsAdd1 : public AbstractGame
{
public:				
	//---------------------------
	// Constructor(s)
	//---------------------------
	ObjectsAdd1();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~ObjectsAdd1();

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
	double m_Angle;
	int m_Speed;
	Control *m_Control;

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	ObjectsAdd1(const ObjectsAdd1& tRef);
	ObjectsAdd1& operator=(const ObjectsAdd1& tRef);
};
