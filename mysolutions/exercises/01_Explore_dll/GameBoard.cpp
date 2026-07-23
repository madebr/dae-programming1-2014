#include "GameBoard.h"


GameBoard::GameBoard(unsigned nb) : m_nb(nb)
{
}

GameBoard::~GameBoard()
{
}

void GameBoard::ApplyBounds()
{

}

void GameBoard::Tick(double deltaTime)
{

}

#define WIDTH 100

void GameBoard::Draw(RECT r)
{
	unsigned width = std::min(GetInnerBoundsWidth(), GetInnerBoundsHeight()) / m_nb;
	auto *const ge = GameEngine::GetSingleton();
	for (unsigned xi = 0, x = innerbounds.left, xn = x + width, c = 0; xi < m_nb; ++xi, x = xn, xn += width, c = xi & 1)
	{
		for (unsigned yi = 0, y = innerbounds.top, yn = y + width; yi < m_nb; ++yi, y = yn, yn+= width, c ^= 1)
		{
			ge->SetColor(c ? WHITE : BLACK);
			ge->FillRect(x, y, xn, yn);
		}
	}
	ge->SetColor(BLACK);
	ge->DrawRect(RECT{ innerbounds.left, innerbounds.top, static_cast<LONG>(innerbounds.left + m_nb * width), static_cast<LONG>(innerbounds.top + m_nb * width) });

}

POINT GameBoard::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += WIDTH;
	res.x = std::max(res.x, sizehint.x);

	res.y += WIDTH;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
