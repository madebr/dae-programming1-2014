#pragma once

#include "StringsResource.h"
#include "GameEngine.h"
#include "ImprovedAbstractGame.h"

#include "GameWidget.h"

#include <array>

#include "StringsApi.h"

class STRINGSSDLL_API StringLab : public ImprovedAbstractGame
{
public:
	StringLab();

	virtual ~StringLab();

	void Initialize(GameSettings &gameSettings);
	void Start();	

	void Tick(double deltaTime);
	void Draw(RECT rect);
	void End();

};
