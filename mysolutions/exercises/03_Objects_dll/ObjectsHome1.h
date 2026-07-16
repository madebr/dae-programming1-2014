//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsHome1.h - version v2_14 sept 2014 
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
// ObjectsHome1 Class																
//-----------------------------------------------------------------
#include "ObjectsApi.h"

class OBJECTSDLL_API ObjectsHome1 : public AbstractGame
{
public:				
	//---------------------------
	// Constructor(s)
	//---------------------------
	ObjectsHome1();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~ObjectsHome1();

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
	Control *m_Ctrl;
	Bitmap *m_BmpMicrosoft;
#pragma warning(push)
#pragma warning(disable:4251)
	std::pair<int, int> m_Glasses;
#pragma warning(pop)
	// -------------------------
	// Datamembers
	// -------------------------

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	ObjectsHome1(const ObjectsHome1& tRef);
	ObjectsHome1& operator=(const ObjectsHome1& tRef);
};
