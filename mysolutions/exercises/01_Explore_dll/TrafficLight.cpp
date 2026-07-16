#include "TrafficLight.h"

#define GREENFLAG		0x1
#define ORANGEFLAG		0x2
#define REDFLAG			0x4


TrafficLight::TrafficLight(bool green, bool orange, bool red) :
m_active((green ? GREENFLAG : 0) | (orange ? ORANGEFLAG : 0) | (red ? REDFLAG : 0))
{
}

TrafficLight::~TrafficLight()
{
}

void TrafficLight::ApplyBounds()
{

}

void TrafficLight::Tick(double deltaTime)
{

}

#define LIGHTHEIGHT 140
#define LIGHTWIDTH 50
#define CIRCLERADIUS 17
#define POLEHEIGHT 70
#define POLEWIDTH 15

void TrafficLight::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();

	ge->SetColor(BLACK);
	const unsigned centerx = innerbounds.left + std::max(LIGHTWIDTH, POLEWIDTH) / 2;

	POINT lp1{ centerx - LIGHTWIDTH / 2, innerbounds.top };
	POINT lp2{ lp1.x + LIGHTWIDTH, lp1.y + LIGHTHEIGHT };
	ge->FillRect(lp1, lp2);

	POINT pp1{ centerx - POLEWIDTH / 2, lp2.y };
	POINT pp2{ pp1.x + POLEWIDTH, pp1.y + POLEHEIGHT };
	ge->FillRect(pp1, pp2);

	COLOR red{ RED };
	red.alpha = m_active & REDFLAG ? 255 : 100;
	COLOR green{ GREEN };
	green.alpha = m_active & GREENFLAG ? 255 : 100;
	COLOR orange{ ORANGE };
	orange.alpha = m_active & ORANGEFLAG ? 255 : 100;

	const unsigned dlcy = LIGHTHEIGHT / 3;
	POINT cc1{ centerx, lp1.y + dlcy / 2 };
	POINT cc2{ centerx, cc1.y + dlcy };
	POINT cc3{ centerx, cc2.y + dlcy };

	ge->SetColor(red);
	ge->FillEllipse(cc1, CIRCLERADIUS, CIRCLERADIUS);

	ge->SetColor(orange);
	ge->FillEllipse(cc2, CIRCLERADIUS, CIRCLERADIUS);

	ge->SetColor(green);
	ge->FillEllipse(cc3, CIRCLERADIUS, CIRCLERADIUS);
}

POINT TrafficLight::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += std::max(POLEWIDTH, LIGHTWIDTH);

	res.y += POLEHEIGHT + LIGHTHEIGHT;
	return res;
}


POINT TrafficLight::Resizable()
{
	return POINT{ 0, 0 };
}
