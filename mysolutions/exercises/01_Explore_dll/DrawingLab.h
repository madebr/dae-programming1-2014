#pragma once
#include "ImprovedAbstractGame.h"

#include <array>

#include "ExploreApi.h"

class EXPLOREDLL_API DrawingLab :
	public ImprovedAbstractGame
{
public:
	DrawingLab();
	virtual ~DrawingLab();

	void Initialize(GameSettings &gameSettings) override;
	void Start() override;
	void End() override;
	void Tick(double deltaTime) override;
	void Draw(RECT rect) override;
	void PostDraw(RECT rect) override;
private:
	std::array<GameWidget *, 10> m_all;
};

