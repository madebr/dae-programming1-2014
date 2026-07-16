#pragma once
#include "ImprovedAbstractGame.h"

#include <array>

#include "MethodsAdvApi.h"

#include <TextBoxWidget.h>
#include <ButtonWidget.h>

class METHODSADVDLL_API MethodsAdvHandsOn :
	public ImprovedAbstractGame
{
public:
	MethodsAdvHandsOn();
	virtual ~MethodsAdvHandsOn();

	virtual void Initialize(GameSettings &gameSettings) override;
	virtual void Start() override;
	virtual void End() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT rect) override;
private:
	void Swap(TextBoxWidget *txt1, TextBoxWidget *txt2);
	void Trim(TextBoxWidget *txt);
#pragma warning(push)
//#pragma warning(disable:)
	std::array<TextBoxWidget *, 3> m_txt;
	std::array<ButtonWidget *, 2> m_btn;
#pragma warning(pop)
};

