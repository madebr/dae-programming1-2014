//-----------------------------------------------------------------
// Game File
// C++ Source - VariablesAdd1.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "VariablesAdd1.h"																				

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------
#define GAME_ENGINE (GameEngine::GetSingleton())

//-----------------------------------------------------------------
// VariablesAdd1 methods																				
//-----------------------------------------------------------------

VariablesAdd1::VariablesAdd1() : m_Length(200), m_Angle(static_cast<float>(M_PI_4))
{
	// nothing to create
}

VariablesAdd1::~VariablesAdd1()																						
{
	// nothing to destroy
}

void VariablesAdd1::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("VariablesAdd1 - Name, First name - group"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void VariablesAdd1::GameStart()
{
	// Insert the code that needs to be executed at the start of the game
}

void VariablesAdd1::GameEnd()
{
	// Insert the code that needs to be executed at the closing of the game
}

void VariablesAdd1::GameTick(double deltaTime)
{
	this->m_Angle += static_cast<float>((100 * M_PI / 180) * deltaTime);
	while (this->m_Angle >= 2 * M_PI)
		this->m_Angle -= static_cast<float>(2 * M_PI);
}

void VariablesAdd1::GamePaint(RECT rect)
{
	GameEngine *ge = GAME_ENGINE;
	const unsigned mx = ge->GetWidth() / 2, my = ge->GetHeight() / 2;

	unsigned lx = mx + static_cast<unsigned>(this->m_Length * std::cos(this->m_Angle));
	unsigned ly = my + static_cast<unsigned>(this->m_Length * std::sin(this->m_Angle));
	ge->DrawLine(mx, my, lx, ly);

}



