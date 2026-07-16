#include "Dice.h"


Dice::Dice()
{
}

Dice::~Dice()
{
}

void Dice::ApplyBounds()
{

}

void Dice::Tick(double deltaTime)
{

}

#define DICEWIDTH 140
#define CIRCLERADIUS 17

void Dice::Draw(RECT)
{
	auto *const ge = GameEngine::GetSingleton();

	ge->SetColor(BLACK);
	RECT r;
	r.left = innerbounds.left;
	r.top = innerbounds.top;
	r.right = r.left + DICEWIDTH;
	r.bottom = r.top + DICEWIDTH;
	ge->FillRoundedRect(r, 2 * CIRCLERADIUS, 2 * CIRCLERADIUS);
	
	ge->SetColor(WHITE);
	unsigned dp = DICEWIDTH / 4;
	POINT eyes[5];
	eyes[0] = POINT{ r.left + dp, r.top + dp };
	eyes[2] = POINT{ eyes[0].x + dp, eyes[0].y + dp };
	eyes[1] = POINT{ eyes[2].x + dp, eyes[0].y };
	eyes[4] = POINT{ eyes[1].x, eyes[2].y + dp };
	eyes[3] = POINT{ eyes[0].x, eyes[4].y };
	for (unsigned i = 0; i < sizeof(eyes) / sizeof(POINT); ++i)
		ge->FillEllipse(eyes[i], CIRCLERADIUS, CIRCLERADIUS);

}

POINT Dice::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += DICEWIDTH;

	res.y += DICEWIDTH;
	return res;
}


POINT Dice::Resizable()
{
	return POINT{ 0, 0 };
}
