//-----------------------------------------------------------------
// Game File
// C++ Source - DAE_Exam.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "DAE_Exam.h"																				

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------
#define GAME_ENGINE (GameEngine::GetSingleton())
#define ORANGEBARSPEED 200

//-----------------------------------------------------------------
// DAE_Exam methods																				
//-----------------------------------------------------------------

DAE_Exam::DAE_Exam()
{
	// nothing to create
}

DAE_Exam::~DAE_Exam()																						
{
	// nothing to destroy
}

void DAE_Exam::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("L_28_B - Anonymous, Maarten - ENGINEERING"));
	gameSettings.SetWindowWidth(440);
	gameSettings.SetWindowHeight(340);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void DAE_Exam::GameStart()
{
	int colors[] = { IDB_ORANGEEYES, IDB_YELLOWEYES, IDB_BLUEEYES };
	for (unsigned i = 0; i < sizeof(colors) / sizeof(*colors); ++i)
	{
		for (unsigned j = 0; j < 2; ++j)
			m_eyes.push_back(new Eye(colors[i], 10 + rand() % 20, POINT{ static_cast<LONG>(235 + j * 170), static_cast<LONG>(120 + i * 80) }));
	}
}

void DAE_Exam::GameEnd()
{
	// Insert the code that needs to be executed at the closing of the game
	for (Eye * eye : m_eyes)
		delete eye;
	m_eyes.clear();
}

void DAE_Exam::GameTick(double deltaTime)
{
	// Change the position of th eorange bar
	if (m_orangeBarDownMovement)
		m_orangeBarPosition += deltaTime * ORANGEBARSPEED;
	else
		m_orangeBarPosition -= deltaTime * ORANGEBARSPEED;
	if (m_orangeBarPosition > 166)
	{
		m_orangeBarPosition = 166 - m_orangeBarPosition + 166;
		m_orangeBarDownMovement = false;

	}
	else if (m_orangeBarPosition < 0)
	{
		m_orangeBarPosition = -m_orangeBarPosition;
		m_orangeBarDownMovement = true;
	}

	// Update the statuses of the eyes
	for (Eye * eye : m_eyes)
		eye->interpretMousePosition(GAME_ENGINE->GetMousePosition());
}

void DAE_Exam::GamePaint(RECT rect)
{
	//Draw the grey rectangle
	GAME_ENGINE->SetColor(COLOR{ 105, 105, 105 });
	GAME_ENGINE->FillRect(RECT{ 0, 0, 80, 170 });

	//Draw the moving orange rectangle (with alpha != 255)
	GAME_ENGINE->SetColor(COLOR{ 255, 127, 0, 200 });
	int orangePos = static_cast<int> (m_orangeBarPosition);// To avoid compile warning
	GAME_ENGINE->FillRect(RECT{ 2, orangePos + 2, 78, orangePos + 166 });

	GAME_ENGINE->SetColor(COLOR{ 0, 0, 0 });
	if (m_orangeBarDownMovement)
		GAME_ENGINE->DrawString(String(300.), 10, 180);
	else
		GAME_ENGINE->DrawString(String(-300.), 10, 180);

	//Local variable holding the total energy (initialize to zero)
	unsigned totalEnergy = 0;

	// Draw the eyes and calculate the total energy level in one loop
	for (Eye * eye : m_eyes)
	{
		eye->Paint();
		totalEnergy += eye->getEnergy();
	}
	// Draw the Strings
	GAME_ENGINE->SetColor(COLOR{ 0, 0, 0 });
	GAME_ENGINE->DrawString(String("L_28_B - Anonymous, Maarten - ENGINEERING"), 85, 20);
	GAME_ENGINE->DrawString(String("Total energy: ") + String(totalEnergy), 85, 40);
}
