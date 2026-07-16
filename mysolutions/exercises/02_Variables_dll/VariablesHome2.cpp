//-----------------------------------------------------------------
// Game File
// C++ Source - VariablesHome2.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "VariablesHome2.h"																				

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------
#define GAME_ENGINE (GameEngine::GetSingleton())
#define CANVASSIZE 480
//-----------------------------------------------------------------
// VariablesHome2 methods																				
//-----------------------------------------------------------------

VariablesHome2::VariablesHome2() : m_Displacement(0)
{
	// nothing to create
}

VariablesHome2::~VariablesHome2()																						
{
	// nothing to destroy
}

void VariablesHome2::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("VariablesHome2 - MAARTEN, FUCK YEAH"));
	gameSettings.SetWindowWidth(CANVASSIZE);
	gameSettings.SetWindowHeight(CANVASSIZE);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void VariablesHome2::GameStart()
{
}

void VariablesHome2::GameEnd()
{
}

void VariablesHome2::GameTick(double deltaTime)
{
	m_Displacement += 100 * deltaTime;
	while (m_Displacement > CANVASSIZE)
		m_Displacement -= CANVASSIZE;
}

void VariablesHome2::GamePaint(RECT rect)
{
	const int side = 100;
	const int disp = int(m_Displacement);

	GAME_ENGINE->SetColor(COLOR(255, 0, 0, 200));
	GAME_ENGINE->FillRect(disp, disp, disp + side, disp + side);

	//CANVASSIZE
	GAME_ENGINE->SetColor(COLOR(0, 255, 0, 200));
	GAME_ENGINE->FillRect(CANVASSIZE - disp - side, disp, CANVASSIZE - disp, disp + side);

	GAME_ENGINE->SetColor(COLOR(0, 0, 255, 200));
	GAME_ENGINE->FillRect(disp, CANVASSIZE - disp - side, disp + side, CANVASSIZE - disp);

	GAME_ENGINE->SetColor(COLOR(255, 255, 0, 200));
	GAME_ENGINE->FillRect(CANVASSIZE - disp - side, CANVASSIZE - disp - side, CANVASSIZE - disp, CANVASSIZE - disp);
}



