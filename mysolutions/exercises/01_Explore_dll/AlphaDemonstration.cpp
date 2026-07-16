#include "AlphaDemonstration.h"


AlphaDemonstration::AlphaDemonstration()
{
}

AlphaDemonstration::~AlphaDemonstration()
{
}

void AlphaDemonstration::ApplyBounds()
{

}

void AlphaDemonstration::Tick(double deltaTime)
{

}

#define SQUAREWIDTH 55

void AlphaDemonstration::Draw(RECT)
{
	auto *const ge = GameEngine::GetSingleton();

	ge->SetColor(BLACK);
	RECT r;
	r.left = innerbounds.left;
	r.top = innerbounds.top;
	r.right = r.left + 5 * SQUAREWIDTH;
	r.bottom = r.top + SQUAREWIDTH;
	ge->FillRect(r);
	COLOR colors[3] =
	{
		COLOR(0, 255, 0, 255),
		COLOR(0, 255, 0, 175),
		COLOR(0, 255, 0, 75)
	};
	for (unsigned i = 0, xl = innerbounds.left, xr = xl + SQUAREWIDTH;
		i < sizeof(colors) / sizeof(COLOR);
		i++, xl += 2*SQUAREWIDTH, xr += 2* SQUAREWIDTH)
	{
		ge->SetColor(colors[i]);
		ge->FillRect(xl, innerbounds.top, xr, innerbounds.bottom);
	}

}

POINT AlphaDemonstration::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += 5 * SQUAREWIDTH;

	res.y += SQUAREWIDTH;
	return res;
}


POINT AlphaDemonstration::Resizable()
{
	return POINT{ 0, 0 };
}
