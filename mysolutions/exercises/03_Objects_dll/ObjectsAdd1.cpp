//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsAdd1.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "ObjectsAdd1.h"																				

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------
#define GAME_ENGINE (GameEngine::GetSingleton())

//-----------------------------------------------------------------
// ObjectsAdd1 methods																				
//-----------------------------------------------------------------

ObjectsAdd1::ObjectsAdd1() : m_Length(200), m_Angle(M_PI_4)
{
	// nothing to create
}

ObjectsAdd1::~ObjectsAdd1()																						
{
	// nothing to destroy
}

void ObjectsAdd1::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("ObjectsAdd1 - Name, First name - group"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void ObjectsAdd1::GameStart()
{
	m_Control = new Control;
	m_Control->SetState(CONTROLSTATE_LEFTRIGHT);
	m_Control->SetBounds(0, GAME_ENGINE->GetHeight() - m_Control->getHeight());
	m_Control->Update();

	m_Speed = 2;
}

void ObjectsAdd1::GameEnd()
{
	delete m_Control;
}

void ObjectsAdd1::GameTick(double deltaTime)
{
	switch (m_Control->Clicked())
	{
	case LEFT:
		this->m_Speed -= 1;
		break;
	case RIGHT:
		this->m_Speed += 1;
		break;
	}

	this->m_Angle += m_Speed * M_PI * deltaTime;
	while (this->m_Angle >= 2 * M_PI)
		this->m_Angle -= 2 * M_PI;
	while (this->m_Angle <= 0)
		this->m_Angle += 2 * M_PI;
}

void ObjectsAdd1::GamePaint(RECT rect)
{
	GameEngine *ge = GAME_ENGINE;
	const unsigned mx = ge->GetWidth() / 2, my = ge->GetHeight() / 2;

	unsigned lx = unsigned(mx + this->m_Length * std::cos(this->m_Angle));
	unsigned ly = unsigned(my + this->m_Length * std::sin(this->m_Angle));
	ge->DrawLine(mx, my, lx, ly);

}



