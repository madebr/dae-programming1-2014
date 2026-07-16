#pragma once
#include "GameEngine.h"

class Eye
{
public:
	// This enemurates all possible states of the eye.
	// Its value is also the position in the bitmap
	enum eyestate { UP = 0, CLOSED = 1, DOWN = 2};
	//Constructor
	Eye(const int bitmap, unsigned initialEnergy, const POINT &position);
	//Destructor
	~Eye();
	//Get the current energy level of this eye
	unsigned getEnergy() const;
	//Interpret the mouse position and change the energy level + showing bitmap
	void interpretMousePosition(const POINT &mousePosition);
	// Paint the eye
	void Paint() const;
private:
	// variable containing the bitmap
	Bitmap *m_bitmap;
	// variable containing the current energy level
	unsigned m_energy;
	// Position of the eye
	const POINT m_position;
	// State of the eye
	eyestate m_eyeState;
};

