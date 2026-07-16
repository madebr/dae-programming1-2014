//-----------------------------------------------------------------
// Game File
// C++ Source - ObjectsAdd2.cpp - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#include "ObjectsAdd2.h"																				

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------
#define GAME_ENGINE (GameEngine::GetSingleton())

//-----------------------------------------------------------------
// O methods																				
//-----------------------------------------------------------------

ObjectsAdd2::ObjectsAdd2() : m_Angle(M_PI_2), m_N(5)
{
	// nothing to create
}

ObjectsAdd2::~ObjectsAdd2()																						
{
	// nothing to destroy
}

void ObjectsAdd2::GameInitialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("ObjectsAdd2 - Name, First name - group"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(480);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void ObjectsAdd2::GameStart()
{
	m_Control = new Control;
	m_Control->SetState(CONTROLSTATE_LEFTRIGHT);
	m_Control->SetBounds(0, GAME_ENGINE->GetHeight() - m_Control->getHeight());
	m_Control->Update();

	m_Speed = 2;
}

void ObjectsAdd2::GameEnd()
{
	delete m_Control;
}

void ObjectsAdd2::GameTick(double deltaTime)
{
	switch (m_Control->Clicked())
	{
	case LEFT:
		m_Speed -= 1;
		break;
	case RIGHT:
		m_Speed += 1;
		break;
	}
	this->m_Angle -= (m_Speed * M_PI) * deltaTime;
	while (this->m_Angle < 0) this->m_Angle += 2 * M_PI;
	while (this->m_Angle > 0) this->m_Angle -= 2 * M_PI;

	GameEngine *ge = GAME_ENGINE;
	if (ge->IsKeyboardKeyReleased('U'))
		this->m_N++;
	if (ge->IsKeyboardKeyReleased('D'))
		this->m_N--;
	if (this->m_N > 256)
		this->m_N = 3;
	else if (this->m_N < 3)
		this->m_N = 256;
}

void ObjectsAdd2::GamePaint(RECT rect)
{
	GameEngine *const ge = GAME_ENGINE;

	ge->SetColor(COLOR(0, 0, 0));
	ge->DrawString(String("Press 'u' or 'd' to increase or decrease the number of borders."), DOUBLE2(ge->GetWidth() / 2 - 200, 10));

	double radius =std::min(ge->GetHeight() / 2, ge->GetWidth() / 4) - 10;

	const DOUBLE2 pentagramCenter = DOUBLE2(ge->GetWidth() / 4, ge->GetHeight() / 2);
	this->PaintXgram(GAME_ENGINE, pentagramCenter, this->m_N, radius, this->m_Angle);

	const DOUBLE2 colorcircleCenter = DOUBLE2(3 * ge->GetWidth() / 4, ge->GetHeight() / 2);
	this->PaintColorCircle(ge, colorcircleCenter, radius - 75, this->m_N, this->m_Angle);
}

void ObjectsAdd2::PaintXgram(GameEngine *ge, DOUBLE2 center, unsigned nb, double radius, double angle, bool drawBg) {
	const COLOR bg = COLOR(238, 232, 170);
	const COLOR fg = COLOR(0, 100, 0);
	const unsigned border = 4;

	if (drawBg) {
		ge->SetColor(fg);
		ge->FillEllipse(center, radius + border, radius + border);
		ge->SetColor(bg);
		ge->FillEllipse(center, radius, radius);
	}

	ge->SetColor(fg);

	double increaser;
	
	if (nb == 6) {
		this->PaintXgram(ge, center, nb / 2, radius, angle, true);
		this->PaintXgram(ge, center, nb / 2, radius, angle + M_PI, false);
		return;
	}
	if (nb & 1)
		increaser = (nb / 2) * 2 * M_PI / nb;
	else
		if ((nb / 2) & 0x1) {
			increaser = (nb / 2 - 2) * 2 * M_PI / nb;
		} else
			increaser = (nb / 2 - 1) * 2 * M_PI / nb;

	double p1angle1 = angle;
	DOUBLE2 p1 = center + radius * DOUBLE2(cos(p1angle1), sin(p1angle1)), p2;
	for (unsigned i = 1; i <= nb; ++i) {
		double p2Angle = angle + increaser * i;
		p2 = center + radius * DOUBLE2(cos(p2Angle), sin(p2Angle));
		ge->DrawLine(p1, p2);
		p1 = p2;
	}
}

COLOR addColorAdditive(const COLOR &c1, const COLOR &c2) {
	return COLOR(c1.red | c2.red, c1.green | c2.green, c1.blue | c2.blue);
}

COLOR _CMYK_RGB(const COLOR &c) {
	return COLOR(255 - c.red, 255 - c.green, 255 - c.blue);
}

COLOR addColorSubstractive(const COLOR &c1, const COLOR &c2) {
	COLOR c1t = _CMYK_RGB(c1), c2t = _CMYK_RGB(c2);
#   define AVG(v1, v2) ((((unsigned) (v1)) + ((unsigned) (v2)))/2)
	COLOR crt = COLOR(AVG(c1t.red, c2t.red), AVG(c1t.green, c2t.green), AVG(c1t.blue, c2t.blue));
	return _CMYK_RGB(crt);
}

void ObjectsAdd2::PaintColorCircle(GameEngine *ge, DOUBLE2 center, double radius, unsigned level, double angle) {
	const unsigned overlap = 2;
	COLOR start[] = {
		COLOR(255, 0, 0),
		COLOR(0, 255, 0),
		COLOR(0, 0, 255)
	};

	const double r_smallcircles = 0.35 * radius;
	for (unsigned i = 0; i < 3; ++i) {

		double _angle = angle + 2 * i * M_PI / 3;
		COLOR c1 = start[i];
		COLOR c3 = start[(i + 1) % 3];

		COLOR c2 = addColorAdditive(c1, c3);

		DOUBLE2 top_E1 = center + 1.5 * radius * DOUBLE2(cos(_angle), sin(_angle));
		DOUBLE2 top_E2 = center + 1.5 * radius * DOUBLE2(cos(_angle + M_PI / 3), sin(_angle + M_PI / 3));
		DOUBLE2 top_E3 = center + 1.5 * radius * DOUBLE2(cos(_angle + 2 * M_PI / 3), sin(_angle + 2 * M_PI / 3));

		DOUBLE2 cE1E2 = Lerp(top_E1, top_E2, 0.5);
		COLOR c_E1E2 = addColorSubstractive(c1, c2);
		ge->SetColor(c_E1E2);
		ge->FillEllipse(cE1E2, r_smallcircles, r_smallcircles);

		DOUBLE2 cE2E3 = Lerp(top_E2, top_E3, 0.5);
		COLOR c_E2E3 = addColorSubstractive(c2, c3);
		ge->SetColor(c_E2E3);
		ge->FillEllipse(cE2E3, r_smallcircles, r_smallcircles);

	}

	const double r_bigcircles = 0.5 * radius + overlap;
	for (unsigned i = 0; i < 3; ++i) {
		COLOR c1 = start[i];

		ge->SetColor(c1);
		double _angle = angle + 2 * i * M_PI / 3;

		DOUBLE2 cE1 = center + radius * DOUBLE2(cos(_angle), sin(_angle));
		ge->FillEllipse(cE1, r_bigcircles, r_bigcircles);

		COLOR c2 = start[(i + 1) % 3];
		COLOR cm = addColorAdditive(c1, c2);
		ge->SetColor(cm);

		DOUBLE2 cE2 = center + radius * DOUBLE2(cos(_angle + M_PI / 3), sin(_angle + M_PI / 3));
		ge->FillEllipse(cE2, r_bigcircles, r_bigcircles);
	}

}
