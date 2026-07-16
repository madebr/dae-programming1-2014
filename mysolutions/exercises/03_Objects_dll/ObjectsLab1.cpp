//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsLab1.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "ObjectsLab1.h"																				
#include "Objects.h"
//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// ObjectsLab1 methods																				
//-----------------------------------------------------------------

ObjectsLab1::ObjectsLab1()
{
	// nothing to create
}

ObjectsLab1::~ObjectsLab1()																						
{
	// nothing to destroy
}

void ObjectsLab1::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("ObjectsLab1 - Anonymous, Maarten - UNKNOWN"));
	gameSettings.SetWindowWidth(630);
	gameSettings.SetWindowHeight(230);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void ObjectsLab1::GameStart()
{
	GameEngine *ge = GameEngine::GetSingleton();
	m_FntBig = new Font(String("Consolas"), 20);
	m_FntSmall = new Font(String("Consolas"), 8);

	m_BtnChange = new Button(String("Change"));
	m_BtnChange->SetBounds(10, 10, 300, 30);
	m_BtnChange->SetFont(String("Consolas"), 20);

	m_BtnReset = new Button(String("Reset"));
	m_BtnReset->SetBounds(10, 40, 300, 30);
	m_BtnReset->SetFont(String("Consolas"), 20);

	m_TxtName = new TextBox();// String("First name, surname"));
	m_TxtName->SetBounds(10, 70, 300, 30);
	m_TxtName->SetEnabled(false);
	m_TxtName->SetFont(String("Consolas"), 20);

	m_BtnStateClicked = new Button(String("Not clicked"));
	m_BtnStateClicked->SetBounds(320, 10, 300, 30);
	m_BtnStateClicked->SetFont(String("Consolas"), 20);

	m_BtnStateReset = new Button(String("Reset"));
	m_BtnStateReset->SetBounds(320, 40, 300, 30);
	m_BtnStateReset->SetFont(String("Consolas"), 20);
	m_BtnStateReset->SetEnabled(false);

	m_BtnUp = new Button();
	m_BtnUp->SetBounds(10, 110, 80, 80);
	m_BtnUp->SetReleasedBitmap(GetObjectsHinstance(), IDB_KENNEY_RELEASEDUP);
	m_BtnUp->SetPressedBitmap(GetObjectsHinstance(), IDB_KENNEY_PRESSEDUP);
	m_BtnUp->SetImageMode(true);

	m_BtnDown = new Button();
	m_BtnDown->SetBounds(90, 110, 80, 80);
	m_BtnDown->SetReleasedBitmap(GetObjectsHinstance(), IDB_KENNEY_RELEASEDDOWN);
	m_BtnDown->SetPressedBitmap(GetObjectsHinstance(), IDB_KENNEY_PRESSEDDOWN);
	m_BtnDown->SetImageMode(true);

	m_BtnDefault = new Button();
	m_BtnDefault->SetBounds(170, 110, 80, 80);
	m_BtnDefault->SetReleasedBitmap(GetObjectsHinstance(), IDB_KENNEY_RELEASEDDEFAULT);
	m_BtnDefault->SetPressedBitmap(GetObjectsHinstance(), IDB_KENNEY_PRESSEDDEFAULT);
	m_BtnDefault->SetImageMode(true);

	ge->SetDefaultFont();

	m_heartOpacity = 0;
	m_BmpEmptyHeart = new Bitmap(GetObjectsHinstance(), IDB_HEARTEMPTY);
	m_BmpEmptyHeart->SetTransparencyColor(COLOR(255, 0, 255));
	m_BmpFullHeart = new Bitmap(GetObjectsHinstance(), IDB_HEARTFULL);
	m_BmpFullHeart->SetTransparencyColor(COLOR(255, 0, 255));
	m_BmpFullHeart->SetOpacity(0);

	m_BtnHeart = new Button(String(m_heartOpacity) + String(" %"));
	m_BtnHeart->SetBounds(320, 170, 50, 30);

	m_NbFemale = 0;
	m_NbMale = 0;

	m_BtnFemale = new Button(String("Female"));
	m_BtnFemale->SetBounds(470, 110, 80, 30);
	m_BtnMale = new Button(String("Male"));
	m_BtnMale->SetBounds(470, 140, 80, 30);
	m_BtnSexTotal = new Button(String("Total"));
	m_BtnSexTotal->SetBounds(470, 170, 80, 30);

	m_TxtSexTotal = new TextBox();
	m_TxtSexTotal->SetBounds(560, 170, 50, 30);
	//m_TxtSexTotal->SetEnabled(false);
}

void ObjectsLab1::GameEnd()
{
	delete m_FntBig;
	delete m_FntSmall;
	m_FntBig = m_FntSmall = nullptr;

	delete m_BtnChange;
	delete m_BtnReset;
	delete m_TxtName;
	m_BtnChange = m_BtnReset = nullptr;
	m_TxtName = nullptr;

	delete m_BtnUp;
	delete m_BtnDown;
	delete m_BtnDefault;
	m_BtnUp = m_BtnDown = m_BtnDefault = nullptr;

	GameEngine *ge = GameEngine::GetSingleton();
	ge->SetDefaultFont();

	delete m_BtnStateClicked;
	delete m_BtnStateReset;
	m_BtnStateClicked = m_BtnStateReset = nullptr;

	delete m_BmpEmptyHeart;
	delete m_BmpFullHeart;
	m_BmpEmptyHeart = m_BmpFullHeart = nullptr;

	delete m_BtnHeart;
	m_BtnHeart = nullptr;

	delete m_BtnFemale;
	delete m_BtnMale;
	delete m_BtnSexTotal;
	m_BtnFemale = m_BtnMale = m_BtnSexTotal = nullptr;

	delete m_TxtSexTotal;
	m_TxtSexTotal = nullptr;
}

void ObjectsLab1::GameTick(double deltaTime)
{
	GameEngine *ge = GameEngine::GetSingleton();

	if (m_BtnChange->IsPressed())
	{
		m_TxtName->SetForeColor(COLOR{ 255, 0, 0 });
		m_TxtName->SetBackColor(COLOR{ 0, 0, 0 });
		m_TxtName->SetEnabled(true);
		m_TxtName->SetText(String("First Name, surname"));
	}
	if (m_BtnReset->IsPressed())
	{
		m_TxtName->SetDefaultBackColor();
		m_TxtName->SetDefaultForeColor();
		m_TxtName->SetEnabled(false);
		m_TxtName->SetText(String(""));
	}

	if (m_BtnStateClicked->IsPressed())
	{
		m_BtnStateClicked->SetText(String("Clicked"));
		m_BtnStateClicked->SetForeColor(COLOR{ 255, 255, 255 });
		m_BtnStateClicked->SetBackColor(COLOR{ 0, 0, 0 });
		m_BtnStateReset->SetEnabled(true);
	}

	if (m_BtnStateReset->IsPressed())
	{
		m_BtnStateClicked->SetText(String("Not clicked"));
		m_BtnStateClicked->SetDefaultForeColor();
		m_BtnStateClicked->SetDefaultBackColor();
		m_BtnStateClicked->SetEnabled(true);
		m_BtnStateReset->SetEnabled(false);
	}

	if (m_BtnUp->IsPressed())
		ge->SetFont(m_FntBig);
	if (m_BtnDown->IsPressed())
		ge->SetFont(m_FntSmall);
	if (m_BtnDefault->IsPressed())
		ge->SetDefaultFont();

	if (m_BtnHeart->IsPressed())
	{
		m_heartOpacity += 5;
		if (m_heartOpacity > 100)
			m_heartOpacity = 0;
		m_BtnHeart->SetText(String(m_heartOpacity) + String(" %"));
		m_BmpFullHeart->SetOpacity(m_heartOpacity / 100.);
	}

	if (m_BtnFemale->IsPressed()) {
		m_NbFemale++;
		m_TxtSexTotal->SetText(String(""));
	}
	if (m_BtnMale->IsPressed()) {
		m_NbMale++;
		m_TxtSexTotal->SetText(String(""));
	}
	if (m_BtnSexTotal->IsPressed()) {
		m_TxtSexTotal->SetText(String(m_NbFemale + m_NbMale));
	}
}

void ObjectsLab1::GamePaint(RECT rect)
{
	GameEngine *ge = GameEngine::GetSingleton();
	ge->DrawString(String("DAE is fun"), 10, 200);

	ge->DrawBitmap(m_BmpEmptyHeart, 320, 110);
	ge->DrawBitmap(m_BmpFullHeart, 320, 110);

	ge->DrawString(String(m_NbFemale), 560, 120);
	ge->DrawString(String(m_NbMale), 560, 150);
}



