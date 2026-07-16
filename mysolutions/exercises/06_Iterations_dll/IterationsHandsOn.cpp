#include "IterationsHandsOn.h"

#define _USE_MATH_DEFINES
#include <math.h>

IterationsHandsOn::IterationsHandsOn() :
	m_NrOfRandCalls(0), m_PaintRandStatics(false), m_TxtRandNrStat(),
	m_BtnNextLetter(String("ABC")), m_AbcLetter('A')
{
}


IterationsHandsOn::~IterationsHandsOn()
{
}

void IterationsHandsOn::Initialize(GameSettings &gameSettings)
{
	EnableFps(true);

	gameSettings.SetWindowTitle(String("IterationsHandsOn - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(450);
	gameSettings.SetWindowHeight(230);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void IterationsHandsOn::Start()
{
	m_TxtRandNrStat.SetBounds(200, 20, 50, 30);
	m_BtnNextLetter.SetBounds(330, 120, 50, 30);
}

void IterationsHandsOn::End()
{

}

void IterationsHandsOn::Tick(double deltaTime)
{
	if (m_TxtRandNrStat.IsEntered())
	{
		int requestedNr = m_TxtRandNrStat.GetText().ToInteger();
		if (requestedNr < 0 || requestedNr > RAND_MAX)
		{
			m_TxtRandNrStat.SetBackColor(COLOR{ 255, 0, 0 });
			m_PaintRandStatics = false;
		}
		else
		{
			m_TxtRandNrStat.SetDefaultBackColor();
			m_NrOfRandCalls = 0;
			m_PaintRandStatics = true;

#if 0
			int randNr = rand();
			++m_NrOfRandCalls;
			while (randNr != requestedNr)
			{
				randNr = rand();
				++m_NrOfRandCalls;
			}
#endif
			int randNr;
			do
			{
				randNr = rand();
				++m_NrOfRandCalls;
			} while (randNr != requestedNr);
		}
	}

	if (m_BtnNextLetter.IsPressed())
		if (m_AbcLetter == 'Z')
			m_AbcLetter = 'A';
		else
			m_AbcLetter++;
}

void IterationsHandsOn::Draw(RECT rect)
{
	GameEngine *const ge = GameEngine::GetSingleton();
	int top = 20;
	int x = 20, y = top, dx = 40, dy = 15;

	// Even numbers in ascending order using a for-loop
	for (int number = 2; number <= 24; number += 2, y +=dy )
		ge->DrawString(String(number), x, y);

	// Even numbers in ascending order using a while-loop
	x += dx;
	y = top;
	int number = 2;
	while (number <= 24)
	{
		ge->DrawString(String(number), x, y);
		y += dy;
		number += 2;
	}

	// Even numbers in ascending order using a do-while-loop
	x += dx;
	y = top;
	number = 2;
	do
	{
		ge->DrawString(String(number), x, y);
		y += dy;
		number += 2;
	} while (number <= 24);

	// Even numbers in descending order using a for-loop
	x += dx;
	y = top;
	for (int number = 24; number >= 2; number -= 2, y += dy)
		ge->DrawString(String(number), x, y);

	// Draw the rand statistics if requested
	if (m_PaintRandStatics)
		ge->DrawString(String(" rand() called ")
			+ String(m_NrOfRandCalls)
			+ String(" times"), 250, 25);

	// 3. How to use the cos and sin functions
	double cosineValue, sineValue, angleInRadians;
	int angleInDegrees = 45;

	// Conversion degrees into radians
	angleInRadians = angleInDegrees * M_PI / 180;

	// Getting the cosine of the angle
	cosineValue = cos(angleInRadians);

	// Getting the sine value of the angle
	sineValue = sin(angleInRadians);

	x = 200, y = 80;
	ge->DrawString(String("Cosine of ") + String(angleInDegrees)
		+ String(" is: ") + String(cosineValue), x, y);
	y += dy;
	ge->DrawString(String("Sine of ") + String(angleInDegrees)
		+ String(" is: ") + String(sineValue), x, y);

	// 4. Nr of digits behind decimal point
	x = 200, y = 120;
	double pi = M_PI;
	for (int digits = 1; digits <= 5; ++digits, y += dy)
		ge->DrawString(String(pi, digits), x, y);

	// 5. ASCII value of character
	x = 330, y = 150;
	int asciiValue = m_AbcLetter;
	ge->DrawString(String(m_AbcLetter) + String(" - ") + String(asciiValue), x, y);

	TCHAR lowerCaseLetter = m_AbcLetter + ('a' - 'A');
	asciiValue = lowerCaseLetter;
	y += dy;
	ge->DrawString(String(lowerCaseLetter) + String(" - ") + String(asciiValue), x, y);
}
