#include "MovingImages.h"

#include "SelectionsResources.h"
#include "ResourceLibrary.h"

MovingImages::MovingImages() :
	bmpPress(KARAMBA(IDB_PRESS)),
	bmpRelease(KARAMBA(IDB_RELEASE)),
	bmpDown(KARAMBA(IDB_DOWN)),
	posPress(0), posRelease(0), posDown(0), timeDown(0)
{
}


MovingImages::~MovingImages()
{
}

void MovingImages::ApplyBounds()
{
}

void MovingImages::Tick(double deltaTime)
{
	auto *const ge = GameEngine::GetSingleton();
	if (ge->IsKeyboardKeyDown('A')) {
		timeDown += deltaTime;
		posDown = int(100 * timeDown);
	}
	if (ge->IsKeyboardKeyPressed('A'))
		posPress += 20;
	if (ge->IsKeyboardKeyReleased('A'))
		posRelease += 20;
	if (ge->IsKeyboardKeyPressed('R'))
	{
		timeDown = 0;
		posPress = posRelease = posDown = 0;
	}
}

void MovingImages::Draw(RECT r)
{
	auto tip = GetSizingTip();
	auto *const ge = GameEngine::GetSingleton();
	int x0 = innerbounds.left;
	int y = innerbounds.top;
	ge->DrawString(String("A: Move - R: Reset"), innerbounds.left, innerbounds.top + tip.spacing);
	ge->DrawBitmap(&bmpPress, x0 + posPress, y += tip.dy);
	y += bmpPress.GetHeight() + tip.spacing;
	ge->DrawBitmap(&bmpRelease, x0 + posRelease, y);
	y += bmpRelease.GetHeight() + tip.spacing;
	ge->DrawBitmap(&bmpDown, x0 + posDown, y);
}

POINT MovingImages::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	res.x += 200;
	res.x = std::max(res.x, sizehint.x);

	auto tip = GetSizingTip();
	res.y += tip.dy + bmpPress.GetHeight() + bmpPress.GetHeight() + bmpDown.GetHeight() + 2 * tip.spacing;
	res.y = std::max(res.y, sizehint.y);

	return res;
}
