#pragma once

#include "StringsResource.h"
#include "GameEngine.h"
#include "TextBoxLimiter.h"

#include "ImprovedAbstractGame.h"
#include "GameWidget.h"

#include "StringsApi.h"

class STRINGSSDLL_API StringsHandsOn : public ImprovedAbstractGame
{
public:
	StringsHandsOn();
	virtual ~StringsHandsOn();

	void Initialize(GameSettings &gameSettings);

	void Start();

	void Tick(double deltaTime);
	void Draw(RECT rect);

	void End();
private:
	String m_DefaultString;
	String m_Quote1{ "Everything should be made as simple as possible, but nog simpler." };

	LimitedTextBox m_TxtNumber;
	TextBox m_TxtResult;
};
