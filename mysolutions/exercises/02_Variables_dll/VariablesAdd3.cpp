//-----------------------------------------------------------------
// Game File
// C++ Source - VariablesAdd3.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "VariablesAdd3.h"																				

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------
#define GAME_ENGINE (GameEngine::GetSingleton())

//-----------------------------------------------------------------
// VariablesAdd3 methods																				
//-----------------------------------------------------------------

VariablesAdd3::VariablesAdd3() : m_Time(0)
{
	// nothing to create
}

VariablesAdd3::~VariablesAdd3()																						
{
	// nothing to destroy
}

void VariablesAdd3::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("VariablesAdd3 - Name, First name - group"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void VariablesAdd3::GameStart()
{
	// Insert the code that needs to be executed at the start of the game
}

void VariablesAdd3::GameEnd()
{
	// Insert the code that needs to be executed at the closing of the game
}

void VariablesAdd3::GameTick(double deltaTime)
{
	this->m_Time += deltaTime;
}

void PaintBackground(GameEngine *ge, DOUBLE2 center, double radius, double &inner, double &outer)
{
	const COLOR c_border(162, 162, 162);
	const COLOR c_bg(230, 230, 230);
	const double w_border = 10, l_thickness = 2;
	const double f_dotFactor = 0.04;

	const double radius_signs = 0.9 * (radius - w_border);

	ge->SetColor(COLOR(0, 0, 0));
	ge->FillEllipse(center, radius, radius);
	ge->SetColor(c_border);
	ge->FillEllipse(center, radius - l_thickness, radius - l_thickness);

	ge->SetColor(COLOR(0, 0, 0));
	ge->FillEllipse(center, radius - w_border, radius - w_border);
	ge->SetColor(c_bg);
	ge->FillEllipse(center, radius - w_border - l_thickness, radius - w_border - l_thickness);

	ge->SetColor(COLOR(0, 0, 0));
	const double radiusCenter = f_dotFactor * radius_signs;
	ge->FillEllipse(center, radiusCenter + 2 * l_thickness, radiusCenter + 2 * l_thickness);
	ge->SetColor(c_bg);
	ge->FillEllipse(center, radiusCenter, radiusCenter);

	ge->SetColor(COLOR(0, 0, 0));
	for (unsigned i = 0; i < 12; ++i) {
		const double dotAngle = 2 * i * M_PI / 12;
		ge->FillEllipse(center + radius_signs * DOUBLE2(cos(dotAngle), sin(dotAngle)), f_dotFactor * radius_signs, f_dotFactor * radius_signs);
		for (unsigned i = 1; i <= 5; ++i) {
			const double lineAngle = dotAngle + 2 * i * M_PI / 60;
			DOUBLE2 dv(cos(lineAngle), sin(lineAngle));

			DOUBLE2 p1 = (1 - f_dotFactor) * radius_signs * dv + center;
			DOUBLE2 p2 = (1 + f_dotFactor) * radius_signs * dv + center;
			ge->DrawLine(p1, p2);
		}
	}

	inner = radiusCenter + l_thickness;
	outer = (1 - f_dotFactor) * radius_signs;
}

#define SPEEDUPFACTOR 20

void VariablesAdd3::GamePaint(RECT rect)
{
	GameEngine *const ge = GameEngine::GetSingleton();
	const DOUBLE2 center = DOUBLE2(ge->GetWidth() / 2, ge->GetHeight() / 2);

	double radius =std::min(ge->GetWidth(), ge->GetHeight()) / 2 - 70;

	double inner, outer;
	PaintBackground(ge, center, radius, inner, outer);
	
	double angle = SPEEDUPFACTOR * this->m_Time / 60 * 2 * M_PI;

	DOUBLE2 dv(cos(angle), sin(angle));
	MATRIX3X2 mr(dv, DOUBLE2(-dv.y, dv.x), center);

	const double arrowsizeFactor = 0.06;
	ge->SetColor(COLOR(0, 0, 0));
	DOUBLE2 p2(0, -outer), p1(0, -inner);
	DOUBLE2 tp1(-arrowsizeFactor * outer, -(1 - 2 * arrowsizeFactor) * outer);
	DOUBLE2 tp2(arrowsizeFactor * outer, -(1 - 2 * arrowsizeFactor) * outer);

	DOUBLE2 _p1 = mr.TransformPoint(p1);
	DOUBLE2 _p2 = mr.TransformPoint(p2);
	DOUBLE2 _tp1 = mr.TransformPoint(tp1);
	DOUBLE2 _tp2 = mr.TransformPoint(tp2);
	ge->DrawLine(_p1, _p2);
	ge->DrawLine(_p2, _tp1);
	ge->DrawLine(_p2, _tp2);
}




