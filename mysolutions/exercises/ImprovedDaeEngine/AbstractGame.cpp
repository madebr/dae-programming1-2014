//-----------------------------------------------------------------
// AbstractGame Object
// C++ Source - AbstractGame.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "EngineResource.h"	// include file to use resources
#include "GameEngine.h" // include file to use the game engine
#include "AbstractGame.h"

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------

#define GAME_ENGINE (GameEngine::GetSingleton())

//-----------------------------------------------------------------
// AbstractGame methods
//-----------------------------------------------------------------
//-----------------------------------------------------------------
// AbstractGame Object
// C++ Header - AbstractGame.h - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//
// AbstractGame is the abstract class which defines the functions that a 
// game class can implement for use in the game engine
//-----------------------------------------------------------------

AbstractGame::AbstractGame()
{
	// nothing to create
}

AbstractGame::~AbstractGame()
{
	// nothing to destroy
}

void AbstractGame::GameInitialize(GameSettings &engineSettings)
{}

void AbstractGame::GameStart(void)
{}

void AbstractGame::GameEnd(void)
{}

void AbstractGame::GamePaint(RECT rect)
{}

void AbstractGame::GameTick(double deltaTime)
{}
