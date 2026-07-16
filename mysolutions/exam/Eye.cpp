#include "Eye.h"

#define GAME_ENGINE GameEngine::GetSingleton()

Eye::Eye(const int bitmap, unsigned initialEnergy, const POINT &position)
	: m_bitmap(new Bitmap(bitmap)), m_position(position), m_energy(initialEnergy),  m_eyeState(UP)
{
}


Eye::~Eye()
{
	//Remove the bitmap
	delete m_bitmap;
	//Unneeded...
	m_bitmap = nullptr;
}

unsigned Eye::getEnergy() const
{
	return m_energy;
}

void Eye::interpretMousePosition(const POINT &mousePosition)
{
	//Only need to calculate something if I have energy
	if (m_energy)
	{
		// If the mouse has moved over the center,
		// I decrement the energy level and change my state accordingly
		if ((m_eyeState == DOWN) && (mousePosition.y < m_position.y))
		{
			m_energy--;
			m_eyeState = UP;
		}
		else if ((m_eyeState == UP) && (mousePosition.y > m_position.y))
		{
			m_energy--;
			m_eyeState = DOWN;
		}
		//Close the eye if I don't have any energy left.
		if (!m_energy)
			m_eyeState = CLOSED;
	}
}
void Eye::Paint() const
{
	GAME_ENGINE->DrawBitmap(m_bitmap, m_position.x - 24, m_position.y - 24, RECT{ 48 * m_eyeState, 0, 48 * m_eyeState + 48, 48 });
	GAME_ENGINE->SetColor(COLOR{ 0, 0, 0 });
	GAME_ENGINE->DrawRect(RECT{ m_position.x - 24, m_position.y - 24, m_position.x + 24, m_position.y + 24 });
	GAME_ENGINE->DrawString(String(m_energy), m_position.x-24, m_position.y+24);
}
