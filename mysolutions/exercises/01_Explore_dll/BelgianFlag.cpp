#include "BelgianFlag.h"


BelgianFlag::BelgianFlag()
{
}

BelgianFlag::~BelgianFlag()
{
}

void BelgianFlag::ApplyBounds()
{

}

void BelgianFlag::Tick(double deltaTime)
{

}

#define FLAGHEIGHT 80
#define FLAGWIDTH 120
#define POLEHEIGHT 80
#define POLEWIDTH  10

void BelgianFlag::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	ge->SetColor(BLACK);

	const unsigned ibHeight = GetInnerBoundsHeight();
	const unsigned ibWidth = GetInnerBoundsWidth();

	//Draw pole
	POINT fp1{ innerbounds.left, innerbounds.top };
	POINT fp2{ static_cast<LONG>(innerbounds.left + POLEWIDTH * ibWidth / (POLEWIDTH + FLAGWIDTH)),
		innerbounds.bottom };
	ge->SetColor(COLOR{0, 100, 0});
	ge->FillRect(fp1, fp2);

	unsigned flagWidth = FLAGWIDTH * ibWidth / (FLAGWIDTH + POLEWIDTH);
	unsigned flagWidth_3 = flagWidth / 3;
	unsigned flagHeight = FLAGHEIGHT * ibHeight / (FLAGHEIGHT + POLEHEIGHT);

	//Draw flag
	POINT bfp1{ fp2.x, innerbounds.top };
	POINT bfp2{static_cast<LONG>(bfp1.x + flagWidth_3), static_cast<LONG>(innerbounds.top + flagHeight)};
	ge->SetColor(BLACK);
	ge->FillRect(bfp1, bfp2);

	POINT yfp1{ bfp2.x, innerbounds.top };
	POINT yfp2{ static_cast<LONG>(yfp1.x + flagWidth_3), bfp2.y};
	ge->SetColor(YELLOW);
	ge->FillRect(yfp1, yfp2);

	POINT rfp1{ yfp2.x, innerbounds.top };
	POINT rfp2{ innerbounds.right, yfp2.y };
	ge->SetColor(RED);
	ge->FillRect(rfp1, rfp2);

}

POINT BelgianFlag::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += POLEWIDTH + FLAGWIDTH;
	//res.x = std::max(res.x, sizehint.x);

	res.y += POLEHEIGHT + FLAGHEIGHT;
	//res.y = std::max(res.y, sizehint.y);
	return res;
}

POINT BelgianFlag::Resizable()
{
	return POINT{ 0, 0 };
}
