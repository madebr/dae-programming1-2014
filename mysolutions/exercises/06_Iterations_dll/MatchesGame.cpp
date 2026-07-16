#include "MatchesGame.h"

#include "IterationsResource.h"

#include "Iterations.h"

#define INITIAL_MATCHES 21

#define TITLE "Push 1, 2 or 3 to take matches from the pile"
#define PLAYER0 "You"
#define PLAYER1 "PC"
#define LOSE "You lost ! Try again ?"
#define WIN  "Congratulations ! You have won !"

MatchesGame::MatchesGame() : m_match(GetIterationsHinstance(), IDB_MATCH), m_left(INITIAL_MATCHES)
{
	m_players[0] = std::make_tuple(String(PLAYER0), std::vector<int>());
	m_players[1] = std::make_tuple(String(PLAYER1), std::vector<int>());
}

MatchesGame::~MatchesGame()
{
}

void MatchesGame::ApplyBounds()
{

}

void MatchesGame::Tick(double deltaTime)
{
	auto *const ge = GameEngine::GetSingleton();
	unsigned take = 0;
	if (ge->IsKeyboardKeyPressed('1') || ge->IsKeyboardKeyPressed(VK_NUMPAD1))
		take = 1;
	if (ge->IsKeyboardKeyPressed('2') || ge->IsKeyboardKeyPressed(VK_NUMPAD2))
		take = 2;
	if (ge->IsKeyboardKeyPressed('3') || ge->IsKeyboardKeyPressed(VK_NUMPAD3))
		take = 3;
	if (take && (m_left >= take)) {
		m_left -= take;
		std::get<1>(m_players[0]).push_back(take);
		if (m_left)
		{
			unsigned pc_take = 1 + (rand() % std::min(3u, m_left));
			m_left -= pc_take;
			std::get<1>(m_players[1]).push_back(pc_take);
		}
	}
}

#include <tuple>

void MatchesGame::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	int x = innerbounds.left, y = innerbounds.top;

	ge->DrawString(String(TITLE), x, y);

	y += tip.fontSize + tip.spacing;
	{
		int xm = x;
		for (unsigned i = 0; i < m_left; ++i, xm += m_match.GetWidth() + tip.spacing)
			ge->DrawBitmap(&m_match, xm, y);
	}

	y += m_match.GetHeight();

	for (auto p : m_players)
	{
		String intermediate = std::get<0>(p) + String(" :");
		int sum = 0;
		for (auto d : std::get<1>(p))
		{
			sum += d;
			intermediate += String(" ") + String(d);
		}
		ge->DrawString(intermediate, x, y);
		y += tip.fontSize + tip.spacing;
		for (int xm = x, i = 0; i < sum; ++i, xm += m_match.GetWidth() + tip.spacing)
			ge->DrawBitmap(&m_match, xm, y);
		y += m_match.GetHeight() + tip.spacing;
	}

	if (m_left == 0)
	{
		String res;
		if (std::get<1>(m_players[0]).size() > std::get<1>(m_players[1]).size())
			res = String(WIN);
		else
			res = String(LOSE);
		ge->DrawString(res, x, y);
	}

}

POINT MatchesGame::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	POINT match_size = POINT{ m_match.GetWidth(), m_match.GetHeight() };
	String("Push "), 
	res.x += std::max(21 * (match_size.x + tip.spacing), String(TITLE).DrawSize().x);
	res.x = std::max(res.x, sizehint.x);

	res.y += 4 * tip.fontSize + 3 * match_size.y + 6 * tip.spacing;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
