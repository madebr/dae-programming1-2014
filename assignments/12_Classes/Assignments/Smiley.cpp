//-----------------------------------------------------
// Name:
// First name:
// Group: 1DAE.
//-----------------------------------------------------

//---------------------------
// Includes
//---------------------------
#include "Smiley.h"

//---------------------------
// Defines
//---------------------------
#define GAME_ENGINE (GameEngine::GetSingleton())

//---------------------------
// Constructor & Destructor
//---------------------------
Smiley::Smiley( double posX, double posY, Bitmap * bmpSmileysPtr )
{
	/*
	o	Copy the arguments into the corresponding data members.
	o	Initialize the velocity data members at a random value within the inclusive range [60,240] and [-240, -60]
	o	Initialize the m_Radius data member to half of the height of the Bitmap object.
	o	Give the 2 bool data members (m_Highest, m_IsSleeping) the value false.
	*/
}

Smiley::~Smiley( )
{
	// nothing to destroy
}

//---------------------------
// Methods
//---------------------------

void Smiley::Tick( double deltaTime )
{
	/*
	o	Only when the smiley is awake, it gets a new position according to the velocity values.
	o	When this new position makes the smiley collide with a screen border then the sense of 
	o	the corresponding velocity parameter should reverse. Just multiply it with -1 to reverse its sense.
	*/
}

void Smiley::Paint( )
{
	/*
	Draws the part of the bitmap according to its state:
	o	If the smiley is sleeping then the sleeping smiley is drawn.
	o	If the smiley is at the highest position (m_IsHighest is true), then the happy smiley is drawn.
	o	If the smiley is near the screen boundaries (20 pixels border), the scared smiley is drawn.
	o	If none of the above conditions is met, the neutral smiley should be drawn.
	*/
}
void Smiley::HitTest( int x, int y )
{
	/*
	If the arguments (x and y) are within the boundaries of the surrounding rectangle 
	then the sleeping state of the smiley changes. 
	*/
}

void Smiley::IncreaseSpeed( )
{
	/*
	Multiplies the velocities by the value 1.05.
	*/
}

void Smiley::DecreaseSpeed( )
{
	/*
	Divides the velocities by the value 1.05. 
	*/
}

void Smiley::SetHighest( bool isHighest )
{
	// Changes the m_Highest property to the parameter value
}

double Smiley::GetYPosition( )
{
	// Returns the Y-position property value
}

bool Smiley::IsSleeping( )
{
	// Returns the Sleeping property value
}





