//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsAdd2.h - version v2_14 sept 2014 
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
// ObjectsAdd2 Class																
//-----------------------------------------------------------------
#include "ObjectsApi.h"

class OBJECTSDLL_API ObjectsAdd2 : public AbstractGame
{
public:
	//---------------------------
	// Constructor(s)
	//---------------------------
	ObjectsAdd2();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~ObjectsAdd2();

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
	void PaintXgram(GameEngine *, DOUBLE2, unsigned, double, double, bool = true);
	void PaintColorCircle(GameEngine *, DOUBLE2, double, unsigned, double);

	// -------------------------
	// Datamembers
	// -------------------------
	double m_Angle;
	int m_Speed;
	unsigned m_N;

	Control *m_Control;

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	ObjectsAdd2(const ObjectsAdd2& tRef);
	ObjectsAdd2& operator=(const ObjectsAdd2& tRef);

};
