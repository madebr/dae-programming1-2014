//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsHome1.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------

#include "Objects.h"
#include "ObjectsHome1.h"																				

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------
#define GAME_ENGINE (GameEngine::GetSingleton())

//-----------------------------------------------------------------
// ObjectsHome1 methods																				
//-----------------------------------------------------------------

ObjectsHome1::ObjectsHome1()
{
	// nothing to create
}

ObjectsHome1::~ObjectsHome1()																						
{
	// nothing to destroy
}

void ObjectsHome1::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("ObjectsHome1 - Anonymous, Maarten - ENGENEERING"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void ObjectsHome1::GameStart()
{
	m_BmpMicrosoft = new Bitmap(GetObjectsHinstance(), IDB_MICROSOFT);
	m_Ctrl = new Control();
	m_Ctrl->SetState(CONTROLSTATE_ALL);
	m_Ctrl->SetBounds(m_BmpMicrosoft->GetWidth(), 0);
	m_Ctrl->Update();
	m_Glasses = { 0, 0 };
}

void ObjectsHome1::GameEnd()
{
	delete m_Ctrl;
	delete m_BmpMicrosoft;
}

void ObjectsHome1::GameTick(double deltaTime)
{
	CONTROLDIRECTION dir = m_Ctrl->Clicked();
	if (dir & UP) {
		m_Glasses.second -= 10;
	}
	if (dir & DOWN) {
		m_Glasses.second += 10;
	}
	if (dir & LEFT) {
		m_Glasses.first -= 10;
	}
	if (dir & RIGHT) {
		m_Glasses.first += 10;
	}
}

void ObjectsHome1::GamePaint(RECT rect)
{
	GameEngine *ge = GameEngine::GetSingleton();
	ge->DrawBitmap(m_BmpMicrosoft);
	ge->SetColor(COLOR{ 255, 255, 255, 220 });
	ge->FillRect(0, 0, m_BmpMicrosoft->GetWidth(), m_BmpMicrosoft->GetHeight());
	RECT r{ m_Glasses.first, m_Glasses.second, m_Glasses.first + 100, m_Glasses.second + 100 };
	ge->DrawBitmap(m_BmpMicrosoft, m_Glasses.first, m_Glasses.second, r);

	ge->SetDefaultFont();
	ge->SetColor(COLOR{ 0, 0, 0 });
	String posStr = String("{ ") + String(static_cast<int>(r.left)) + String(", ") + String(static_cast<int>(r.top))
		+ String(", ") + String(static_cast<int>(r.right)) + String(", ") + String(static_cast<int>(r.bottom)) + String(" }");
	ge->DrawString(posStr, 10, m_BmpMicrosoft->GetHeight());

}



