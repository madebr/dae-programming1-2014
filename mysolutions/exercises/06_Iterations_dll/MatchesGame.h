#pragma once
#include "GameWidget.h"

#include <array>
#include <tuple>
#include <vector>

#include "IterationsApi.h"

class ITERATIONSDLL_API MatchesGame :
	public GameWidget
{
public:
	MatchesGame();
	virtual ~MatchesGame();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
	Bitmap m_match;
	unsigned m_left;
	std::array<std::tuple<String, std::vector<int>>, 2> m_players;
};
