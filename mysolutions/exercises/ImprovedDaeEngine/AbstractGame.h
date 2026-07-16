//-----------------------------------------------------------------
// AbstractGame Object
// C++ Header - AbstractGame.h - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//
// AbstractGame is the abstract class which defines the functions that a 
// game class can implement for use in the game engine
//-----------------------------------------------------------------

#pragma once

#include "ImprovedDaeEngine.h"

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tchar.h>
class GameSettings;
//-----------------------------------------------------------------
// AbstractGame Class
//-----------------------------------------------------------------
class DAEDLL_API AbstractGame
{
public : 	
	AbstractGame();

	virtual ~AbstractGame();

	virtual void GameInitialize(GameSettings &engineSettings);
	virtual void GameStart(void);
	virtual void GameEnd(void);
	virtual void GamePaint(RECT rect);
	virtual void GameTick(double deltaTime);

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	AbstractGame(const AbstractGame& agRef) =delete;
	AbstractGame& operator=(const AbstractGame& agRef) =delete;
};