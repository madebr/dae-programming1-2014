#pragma once

#include "StringsResource.h"
#include "GameEngine.h"
#include "ImprovedAbstractGame.h"
#include "GameWidget.h"

#include "StringsApi.h"

class STRINGSSDLL_API StringHome : public ImprovedAbstractGame
{
public:				
	StringHome();
	virtual ~StringHome();

	void Initialize(GameSettings &gameSettings);
	void Start();

	void Tick(double deltaTime);
	void Draw(RECT rect);
	void End();
};
