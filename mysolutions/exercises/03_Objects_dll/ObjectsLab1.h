//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsLab1.h - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Student data
// Name:
// Group:
//-----------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------

#include "ObjectsResource.h"
#include "GameEngine.h"
#include "AbstractGame.h"

//-----------------------------------------------------------------
// ObjectsLab1 Class																
//-----------------------------------------------------------------
#include "ObjectsApi.h"

class OBJECTSDLL_API ObjectsLab1 : public AbstractGame
{
public:				
	//---------------------------
	// Constructor(s)
	//---------------------------
	ObjectsLab1();

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~ObjectsLab1();

	//---------------------------
	// General Methods
	//---------------------------

	void GameInitialize(GameSettings &gameSettings);
	void GameStart();				
	void GameEnd();
	void GameTick(double deltaTime);
	void GamePaint(RECT rect);


	// -------------------------
	// Member functions
	// -------------------------

private:
	// -------------------------
	// Member functions
	// -------------------------

	// -------------------------
	// Datamembers
	// -------------------------
	Font *m_FntSmall = nullptr, *m_FntBig = nullptr;

	Button *m_BtnChange = nullptr, *m_BtnReset = nullptr;
	TextBox *m_TxtName = nullptr;

	Button *m_BtnUp = nullptr, *m_BtnDown = nullptr, *m_BtnDefault = nullptr;

	Button *m_BtnStateClicked = nullptr, *m_BtnStateReset = nullptr;

	unsigned char m_heartOpacity;
	Bitmap *m_BmpEmptyHeart = nullptr, *m_BmpFullHeart = nullptr;
	Button *m_BtnHeart = nullptr;

	Button *m_BtnFemale = nullptr, *m_BtnMale = nullptr, *m_BtnSexTotal = nullptr;
	TextBox *m_TxtSexTotal;

	int m_NbFemale, m_NbMale;

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	ObjectsLab1(const ObjectsLab1& tRef);
	ObjectsLab1& operator=(const ObjectsLab1& tRef);
};
