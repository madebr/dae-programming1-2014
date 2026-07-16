#include "Bomb.h"

#include "SelectionsHome2.h"

Bomb::Bomb(SelectionsHome2 *parent) : busy(false), pos(0), m_parent(parent)
{
}


Bomb::~Bomb()
{
}

void Bomb::ApplyBounds()
{

}

void Bomb::Tick(double deltaTime)
{
	auto *const ge = GameEngine::GetSingleton();

	const int side =std::min(GetInnerBoundsWidth(), GetInnerBoundsHeight());
	const int bombsize = side / 5;

	if (busy) {
		const int speed = 4;
		pos += speed;
		if (pos > side / 2) {
			pos = 0;
			busy = false;
		}
	}

#define ISIN(M) ((M.x > innerbounds.left + side / 2 - bombsize / 2) && (M.x < innerbounds.left + side / 2 + bombsize / 2) \
		&& (M.y > innerbounds.top + side / 2 - bombsize / 2) && (M.y < innerbounds.top + side / 2 + bombsize / 2))

	if (ge->IsMouseButtonPressed(VK_LBUTTON))
	{
		POINT mouse = ge->GetMousePosition();
		if ISIN(mouse)
			Detonate();
	}

	if (ge->IsMouseButtonPressed(VK_RBUTTON))
	{
		POINT mouse = ge->GetMousePosition();
		if ISIN(mouse)
			DetonateParent();
	}
}

void Bomb::Detonate()
{
	busy = true;
}

void Bomb::DetonateParent()
{
	if (m_parent)
		m_parent->Detonate();
}

void Bomb::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();

	const int side =std::min(GetInnerBoundsWidth(), GetInnerBoundsHeight());
	const int bombsize = side / 5;

	if (!busy) {
		ge->SetColor(COLOR(0, 0, 0));
		ge->FillRect(innerbounds.left + side / 2 - bombsize / 2, innerbounds.top + side / 2 - bombsize / 2, innerbounds.left + side / 2 + bombsize / 2, innerbounds.top + side / 2 + bombsize / 2);
		ge->SetColor(COLOR(255, 255, 255));
		ge->DrawString(String("Click here"), innerbounds.left + side / 2 - bombsize / 2 + 4, innerbounds.top + side / 2 - 8);
	}
	else {
		ge->SetColor(COLOR(0, 0, 0));
		ge->DrawRect(innerbounds.left + side / 2 - bombsize / 2, innerbounds.top + side / 2 - bombsize / 2, innerbounds.left + side / 2 + bombsize / 2, innerbounds.top + side / 2 + bombsize / 2);
		ge->SetColor(COLOR(255, 0, 0));
		//pos = 0;
		int dpmin = pos;
		int dpmax = dpmin + bombsize / 2;
		ge->FillRect(innerbounds.left + side / 2 + dpmin, innerbounds.top + side / 2 + dpmin, innerbounds.left + side / 2 + dpmax, innerbounds.top + side / 2 + dpmax);
		ge->FillRect(innerbounds.left + side / 2 - dpmax, innerbounds.top + side / 2 - dpmax, innerbounds.left + side / 2 - dpmin, innerbounds.top + side / 2 - dpmin);
		ge->FillRect(innerbounds.left + side / 2 + dpmin, innerbounds.top + side / 2 - dpmax, innerbounds.left + side / 2 + dpmax, innerbounds.top + side / 2 - dpmin);
		ge->FillRect(innerbounds.left + side / 2 - dpmax, innerbounds.top + side / 2 + dpmin, innerbounds.left + side / 2 - dpmin, innerbounds.top + side / 2 + dpmax);
	}
}

POINT Bomb::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += 100;
	res.x = std::max(res.x, sizehint.x);

	res.y += 100;
	res.y = std::max(res.y, sizehint.y);

	return res;
}
