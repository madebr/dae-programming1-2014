//-----------------------------------------------------------------
// Game File
// C++ Source - SelectionsHandsOn.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "SelectionsHandsOn.h"

//-----------------------------------------------------------------
// SelectionsHandsOn methods																				
//-----------------------------------------------------------------

SelectionsHandsOn::SelectionsHandsOn() :
	m_BtnRandomPtr(nullptr),
	m_KeyPressedCntr(0), m_KeyReleasedCntr(0), m_KeyDownTime(0)
{
	// nothing to create
}

SelectionsHandsOn::~SelectionsHandsOn()																						
{
	// nothing to destroy
}

void SelectionsHandsOn::Initialize(GameSettings &gameSettings)
{
	EnableFps(true);

	gameSettings.SetWindowTitle(String("SelectionsHandsOn - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(800);
	gameSettings.SetWindowHeight(200);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void SelectionsHandsOn::Start()
{
	m_BtnRandomPtr = new Button(String("Random"));
	m_BtnRandomPtr->SetBounds(10, 10, 200, 30);

	m_RandomNr = 1 + rand() % 7;
}

void SelectionsHandsOn::End()
{
	delete m_BtnRandomPtr;
	m_BtnRandomPtr = nullptr;
}

void SelectionsHandsOn::Tick(double deltaTime)
{
	auto *const ge = GameEngine::GetSingleton();

	if (m_BtnRandomPtr->IsPressed())
	{
		m_RandomNr = 1 + rand() % 7;
	}

	// Check the keyboard keys
	if (ge->IsKeyboardKeyPressed('A'))
		m_KeyPressedCntr++;

	if (ge->IsKeyboardKeyReleased('A'))
		m_KeyReleasedCntr++;

	if (ge->IsKeyboardKeyDown('A'))
		m_KeyDownTime += deltaTime;
}

void SelectionsHandsOn::Draw(RECT rect)
{
	int x = 10, y = 60, dy = 20;
	auto *const ge = GameEngine::GetSingleton();

	String p = String(m_RandomNr);;
	// Show the random number
	ge->DrawString(String("Random number: ") + p, x, y);

	// Show whether it is a weekend day or a school day
	y += dy;
	const char *part1;
	if (m_RandomNr < 6)
		part1 = ": school day";
	else
		part1 = ": weekend day";
	ge->DrawString(p + String(part1), x, y);
	
	// Show in which part of the week
	const char *part2;
	switch (m_RandomNr)
	{
	case 1: part2 = ": start of the week"; break;
	case 2:
	case 3:
	case 4: part2 = ": middle of the week"; break;
	case 5: part2 = ": nearly weekend"; break;
	case 6:
	case 7: part2 = ": weekend"; break;
	default: part2 = ""; break;
	}
	ge->DrawString(p + String(part2), x, y += dy);
	
	// Show day of the week
	const char *part3;
	switch (m_RandomNr)
	{
	case 1: part3 = ": Monday"; break;
	case 2: part3 = ": Tuesday"; break;
	case 3: part3 = ": Wednesday"; break;
	case 4: part3 = ": Thursday"; break;
	case 5: part3 = ": Friday"; break;
	case 6: part3 = ": Saturday"; break;
	case 7:  part3 = ": Sunday"; break;
	default: part3 = ""; break;
	}
	ge->DrawString(p + String(part3), x, y += dy);

	// Sorting numbers
	int nr1 = 3, nr2 = 2, nr3 = 1;
	x = 400; y = 10;
	ge->DrawString(String("Before sorting:"), x, y);
	ge->DrawString(String(nr1) + String("\t") + String(nr2) + String("\t") + String(nr3), x, y += dy);
	if (nr1 > nr2) // 1st step
	{
		// switch
		int saveNr1 = nr1;
		nr1 = nr2;
		nr2 = saveNr1;
	}
	if (nr2 > nr3) // 2nd step
	{
		// switch
		int saveNr2 = nr2;
		nr2 = nr3;
		nr3 = saveNr2;
	}
	if (nr1 > nr2) // 3rd step
	{
		// switch
		int saveNr1 = nr1;
		nr1 = nr2;
		nr2 = saveNr1;
	}
	ge->DrawString(String("After sorting:"), x, y += dy);
	ge->DrawString(String(nr1) + String("\t") + String(nr2) + String("\t") + String(nr3), x, y += dy);

	// Checking keyboard keys
	ge->DrawString(String("A key is ") + String(m_KeyPressedCntr) + String(" pressed"), x, y += 2 * dy);
	ge->DrawString(String("A key is ") + String(m_KeyReleasedCntr) + String(" released"), x, y += dy);
	ge->DrawString(String("A key was during ") + String(m_KeyDownTime, 4) + String(" seconds down"), x, y += dy);

	// The mouse position
	POINT mousePosition = ge->GetMousePosition();
	ge->FillEllipse(mousePosition.x, mousePosition.y, 4, 4);
}



