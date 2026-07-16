#pragma once
#include "ImprovedAbstractGame.h"

#include <array>

#include "SpinningLines.h"

#include "IterationsApi.h"

class ITERATIONSDLL_API IterationsHome2 :
	public ImprovedAbstractGame
{
public:
	IterationsHome2();
	virtual ~IterationsHome2();

	void Initialize(GameSettings &gameSettings);
	void Start();
	void End();
	void Tick(double deltaTime);
	void Draw(RECT rect);
private:
	std::array < SpinningLines*, 2 > m_sl;
	String *m_text;
	void updateInfoString();
};

