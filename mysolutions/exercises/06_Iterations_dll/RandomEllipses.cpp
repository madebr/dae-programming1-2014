#include "RandomEllipses.h"


RandomEllipses::RandomEllipses(unsigned nb) : m_nb(nb)
{
}

RandomEllipses::~RandomEllipses()
{
}

void RandomEllipses::ApplyBounds()
{

}

void RandomEllipses::Tick(double deltaTime)
{

}

void RandomEllipses::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	for (unsigned i = 0; i < m_nb; ++i)
	{
		unsigned cx = innerbounds.left + 1 + rand() % (GetInnerBoundsWidth() - 2);
		unsigned cy = innerbounds.top + 1 + rand() % (GetInnerBoundsHeight() - 2);
		unsigned ex = rand() % (std::min(cx - innerbounds.left, innerbounds.right - cx));
		unsigned ey = rand() % (std::min(cy - innerbounds.top, innerbounds.bottom - cy));
		COLOR c;
		switch (rand() % 3)
		{
		case 0:
			c = RED; break;
		case 1:
			c = GREEN; break;
		default:
			c = BLUE; break;
		}
		ge->SetColor(c);
		ge->DrawEllipse(cx, cy, ex, ey);
	}
}

POINT RandomEllipses::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += 0;
	res.x = std::max(res.x, sizehint.x);

	res.y += 0;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
