//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsHandsOn.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "ObjectsHandsOn.h"																				
#include "Objects.h"
//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// ObjectsHandsOn methods																				
//-----------------------------------------------------------------

ObjectsHandsOn::ObjectsHandsOn()
{
	// nothing to create
}

ObjectsHandsOn::~ObjectsHandsOn()																						
{
	// nothing to destroy
}

void ObjectsHandsOn::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("ObjectsHandsOn - Name, First name - group"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void ObjectsHandsOn::GameStart()
{
	this->m_BtnHelloPtr = new Button(String("Hello"));
	this->m_BtnHelloPtr->SetBounds(10, 10, 100, 30);

	this->m_BtnStartEnginePtr = new Button();
	this->m_BtnStartEnginePtr->SetBounds(200, 10, 190, 49);
	this->m_BtnStartEnginePtr->SetReleasedBitmap(GetObjectsHinstance(), IDB_BLUEPRESSEDBUTTON);
	this->m_BtnStartEnginePtr->SetPressedBitmap(GetObjectsHinstance(), IDB_BLUERELEASEDBUTTON);
	this->m_BtnStartEnginePtr->SetImageMode(true);

	this->m_TxtInputPtr = new TextBox();
	this->m_TxtInputPtr->SetBounds(10, 50, 100, 30);

	this->m_FntBigPtr = new Font(String("verdana"), 20);

	//this->m_BmpDaePtr = new Bitmap(String("./Resources/DAE.png"));
	this->m_BmpDaePtr = new Bitmap(GetObjectsHinstance(), IDB_DAE);
}

void ObjectsHandsOn::GameEnd()
{
	delete this->m_BtnHelloPtr;
	this->m_BtnHelloPtr = nullptr;

	delete this->m_BtnStartEnginePtr;
	this->m_BtnStartEnginePtr = nullptr;

	delete this->m_TxtInputPtr;
	this->m_TxtInputPtr = nullptr;
	
	delete this->m_FntBigPtr;
	this->m_FntBigPtr = nullptr;

	delete this->m_BmpDaePtr;
	this->m_BmpDaePtr = nullptr;
}

void ObjectsHandsOn::GameTick(double deltaTime)
{
	GameEngine *ge = GameEngine::GetSingleton();
	if (this->m_BtnHelloPtr->IsPressed())
		ge->MessageBox(String("Hello DAE"));
	if (this->m_TxtInputPtr->IsEntered())
		ge->MessageBox(String("I'm a DAEer"));
}

void ObjectsHandsOn::GamePaint(RECT rect)
{
	GameEngine *ge = GameEngine::GetSingleton();
	int x = 10, y = 100;

	// Using a big font
	ge->SetFont(this->m_FntBigPtr);
	ge->DrawString(String("Big Font"), x, y);

	// Using the default font
	y += 30;
	ge->SetDefaultFont();
	ge->DrawString(String("Default Font"), x, y);

	// Draw the DAE image 4 times
	int width = this->m_BmpDaePtr->GetWidth();
	int height = this->m_BmpDaePtr->GetHeight();

	y += 30;
	ge->DrawBitmap(this->m_BmpDaePtr, x, y);
	x += width;
	ge->DrawBitmap(this->m_BmpDaePtr, x, y);
	y += height + 30;
	x = 10;
	ge->DrawBitmap(this->m_BmpDaePtr, x, y);
	x += width;
	ge->DrawBitmap(this->m_BmpDaePtr, x, y);

	// Draw the DIGITAL ARTS -part of the bitmap
	x = 10;
	y += height + 30;
	RECT part{ 8, 39, 85, 52 };
	ge->DrawBitmap(this->m_BmpDaePtr, x, y, {8, 39, 85, 52});
}



