//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsHandsOn.h - version v2_14 sept 2014 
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

//-----------------------------------------------------------------
// ObjectsHandsOn Class																
//-----------------------------------------------------------------
#include "ObjectsApi.h"

class OBJECTSDLL_API ObjectsHandsOn : public AbstractGame
{
public:				
	//---------------------------
	// Constructor(s)
	//---------------------------
	ObjectsHandsOn();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~ObjectsHandsOn();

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

	Button  *m_BtnHelloPtr = nullptr;
	Button  *m_BtnStartEnginePtr = nullptr;
	TextBox *m_TxtInputPtr = nullptr;
	Font    *m_FntBigPtr = nullptr;
	Bitmap  *m_BmpDaePtr = nullptr;

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	ObjectsHandsOn(const ObjectsHandsOn& tRef);
	ObjectsHandsOn& operator=(const ObjectsHandsOn& tRef);
};
