#pragma once
#include "GameWidget.h"
#include "TextBoxLimiter.h"

#include "StringsApi.h"

class STRINGSSDLL_API CashRegister :
	public GameWidget
{
public:
	CashRegister();
	~CashRegister();
	void Tick(double deltaTime);
	void Draw(RECT r);
	void ApplyBounds();
private:
	LimitedTextBox txtArticlePrice;
	TextBox txtTotalPrice;
	String strArticles;
	double totalPriceArticles;

	POINT SizeHint(POINT size = POINT{ -1, -1 });
};

