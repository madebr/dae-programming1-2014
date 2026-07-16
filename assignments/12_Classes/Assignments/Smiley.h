#pragma once
//-----------------------------------------------------
// Name:
// First name:
// Group: 1DAE.
//-----------------------------------------------------

//-----------------------------------------------------
// Include Files
//-----------------------------------------------------
#include "GameEngine.h"

//-----------------------------------------------------
// Smiley Class									
//-----------------------------------------------------
class Smiley
{
public:
	Smiley( double posX, double posY, Bitmap * bmpSmileysPtr );	// Constructor
	virtual ~Smiley( );			// Destructor

	// C++11 make the class non-copyable
	Smiley( const Smiley& ) = delete;
	Smiley& operator=( const Smiley& ) = delete;
	//-------------------------------------------------
	// Methods - Member functions							
	//-------------------------------------------------
	void Tick( double deltaTime );
	void Paint( );
	void HitTest( int x, int y );
	void IncreaseSpeed( );
	void DecreaseSpeed( );
	void SetHighest( bool isHeighest );
	double GetYPosition( );
	bool IsSleeping( );
	
private: 
	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
	Bitmap * m_BmpSmileysPtr;
	int  m_Radius;
	double m_PosX, m_PosY;
	double m_VelocityX, m_VelocityY;
	bool m_IsHighest, m_IsSleeping;
};

 
