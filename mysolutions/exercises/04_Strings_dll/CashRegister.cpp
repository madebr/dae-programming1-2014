#include "CashRegister.h"


CashRegister::CashRegister() :
	txtArticlePrice(LTBValType::LIMITDOUBLE), txtTotalPrice(),
	strArticles(),
	totalPriceArticles(0)
{
}


CashRegister::~CashRegister()
{
}

void CashRegister::ApplyBounds()
{
	GameEngine *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	const int width = GetInnerBoundsWidth();
	auto wtip = GetTxtWidthTip(tip, width, 2);

	int x = innerbounds.left + wtip.dx, y = innerbounds.top;
	txtArticlePrice.SetBounds(x, y, wtip.txtWidth, tip.txtHeight);
	txtTotalPrice.SetBounds(x, y += tip.dy, wtip.txtWidth, tip.txtHeight);
	txtTotalPrice.SetEnabled(false);
	txtTotalPrice.SetText(String(totalPriceArticles));

}

void CashRegister::Tick(double deltaTime)
{
	if (txtArticlePrice.IsEntered())
	{
		String strArticlePrice = txtArticlePrice.GetText();
		txtArticlePrice.SetText(String());
		double articlePrice = strArticlePrice.ToDouble();
		if (articlePrice != 0)
		{
			totalPriceArticles += articlePrice;
			txtTotalPrice.SetText(String(totalPriceArticles));
			strArticles = String(articlePrice) + String('\n') + strArticles;
		}
	}
}


void CashRegister::Draw(RECT r)
{
	GameEngine *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	const int width = GetInnerBoundsWidth();
	auto wtip = GetTxtWidthTip(tip, width, 2);

	int x = innerbounds.left, y = innerbounds.top + tip.spacing;
	ge->DrawString(String("Article price"), x, y);
	ge->DrawString(String("Total price"), x, y += tip.dy);
	ge->DrawString(String("Detail"), x, y += tip.dy);
	ge->DrawString(strArticles, x + wtip.dx, y, innerbounds.right, innerbounds.bottom);
}

POINT CashRegister::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}