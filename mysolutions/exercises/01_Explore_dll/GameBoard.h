#pragma once
#include "GameWidget.h"

#include "ExploreApi.h"

class EXPLOREDLL_API GameBoard :
	public GameWidget
{
public:
	GameBoard(unsigned nb = 3);
	virtual ~GameBoard();
private:
	unsigned m_nb;
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
};
