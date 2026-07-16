//-----------------------------------------------------------------
// Game File
// C++ Source - VariablesHome1.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

#include "VariablesHome1.h"									
#define GAME_ENGINE (GameEngine::GetSingleton())

VariablesHome1::VariablesHome1() : m_Time(0)
{
}

VariablesHome1::~VariablesHome1()																						
{
}

void VariablesHome1::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("MAARTEN"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void VariablesHome1::GameStart()
{
}

void VariablesHome1::GameEnd()
{
}

void VariablesHome1::GameTick(double deltaTime)
{
	m_Time += deltaTime;
}

void VariablesHome1::GamePaint(RECT rect)
{
	//Avoid letting m_Time become too large (float will become unstable)
	while (m_Time > 256) m_Time -= 256;

	//Calculate the color value
	int color = int(m_Time * 100) % 256;
	int _color = 255 - color;

	//Define the colors of the first row in an array
	COLOR colors[] = 
	{
		COLOR(color, 0, 0),
		COLOR(color, color, 0),
		COLOR(0, color, 0),
		COLOR(0, color, color),
		COLOR(0, 0, color)
	};

	//Define the (x,y) start position of the first circle
	int x = 60, y = 60;
	
	//Dimensions of the outer and inner circle
	const int dy = 50, dz = 40;

	//Vertical spacing of the text, row height and column width
	const int dtext = 12, rowHeight = 130, columnWidth = 110;

	//Iterate over every color in the colors array
	for (COLOR c : colors) {
		//Calculate the "conjugate" opaque color
		COLOR _c = COLOR(255 - c.red, 255 - c.green, 255 - c.blue);

		GAME_ENGINE->SetColor(COLOR(0, 0, 0));

		//Draw the black outer circles
		GAME_ENGINE->FillEllipse(x, y, dy, dy);
		GAME_ENGINE->FillEllipse(x, y + rowHeight, dy, dy);

#		define COLORSTRING(c) (String((c).red) + String(",") + String((c).green) + String(",") + String((c).blue))
		//Draw the colors as text
		GAME_ENGINE->DrawString(COLORSTRING(c), x - dy, y + dy + dtext);
		GAME_ENGINE->DrawString(COLORSTRING(_c), x - dy, y + rowHeight +dy + dtext);

		//Draw the colored inner circles
		GAME_ENGINE->SetColor(c);
		GAME_ENGINE->FillEllipse(x, y, dz, dz);
		GAME_ENGINE->SetColor(_c);
		GAME_ENGINE->FillEllipse(x, y + rowHeight, dz, dz);

		x += columnWidth;
	}

}



