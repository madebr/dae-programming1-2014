#include "House.h"


House::House()
{
}

House::~House()
{
}

void House::ApplyBounds()
{

}

void House::Tick(double deltaTime)
{

}

#define WALLHEIGHT 90
#define HOUSEWIDTH 140
#define ROOFHEIGHT 70

void House::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	ge->SetColor(BLACK);

	const unsigned ibHeight = GetInnerBoundsHeight();
	const unsigned ibWidth = GetInnerBoundsWidth();

	unsigned wallHeight = WALLHEIGHT * ibHeight / (WALLHEIGHT + ROOFHEIGHT);
	//unsigned roofHeight = ibHeight - wallHeight;

	POINT p1{ innerbounds.left,  innerbounds.bottom };
	POINT p2{ innerbounds.right, innerbounds.bottom };
	POINT p3{ innerbounds.right, static_cast<LONG>(innerbounds.bottom - wallHeight) };
	POINT p4{ innerbounds.left, p3.y };
	POINT roof{(innerbounds.left + innerbounds.right)/2, innerbounds.top};

	ge->DrawLine(p1, p2);
	ge->DrawLine(p2, p3);
	ge->DrawLine(p3, p4);
	ge->DrawLine(p4, p1);

	ge->DrawLine(p3, roof);
	ge->DrawLine(p4, roof);

}

POINT House::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += HOUSEWIDTH;
	//res.x = std::max(res.x, sizehint.x);

	res.y += WALLHEIGHT + ROOFHEIGHT;
	//res.y = std::max(res.y, sizehint.y);
	return res;
}

POINT House::Resizable()
{
	return POINT{ 0, 0 };
}
