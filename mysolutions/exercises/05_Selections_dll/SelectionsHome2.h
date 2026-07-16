#pragma once
#include "ImprovedAbstractGame.h"
#include "SelectionsApi.h"

class Bomb;

class SELECTIONSDLL_API SelectionsHome2 :
	public ImprovedAbstractGame
{
public:
	SelectionsHome2();
	~SelectionsHome2();
	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
private:
#pragma warning(push)
#pragma warning(disable:4251)
	std::vector<Bomb *> m_bombs;
#pragma warning(pop)
public:
	void Detonate();
};

