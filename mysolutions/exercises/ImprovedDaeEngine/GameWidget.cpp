#include "GameWidget.h"

ResizableVirtualGameWidget::ResizableVirtualGameWidget() : border(0)
{
}
ResizableVirtualGameWidget::~ResizableVirtualGameWidget()
{
}

ResizableVirtualGameWidget *ResizableVirtualGameWidget::SetOuterBounds(RECT r)
{
	outerbounds = r;
	return this;
}

ResizableVirtualGameWidget *ResizableVirtualGameWidget::SetOuterBounds(POINT pos, POINT size)
{
	outerbounds = RECT{ pos.x, pos.y, pos.x + size.x, pos.y + size.y };
	return this;
}

RECT ResizableVirtualGameWidget::GetOuterBounds() const
{
	return outerbounds;
}

int ResizableVirtualGameWidget::GetInnerBoundsWidth() const
{
	return innerbounds.right - innerbounds.left;
}

int ResizableVirtualGameWidget::GetInnerBoundsHeight() const
{
	return innerbounds.bottom - innerbounds.top;
}

POINT ResizableVirtualGameWidget::GetCenter() const
{
	return POINT{(innerbounds.left + innerbounds.right) / 2,
		(innerbounds.top + innerbounds.bottom) / 2};
}

POINT ResizableVirtualGameWidget::SizeHint(POINT size)
{
	POINT res;
	res.x = 2 * border;
	res.y = 2 * border;
	return res;
}

POINT ResizableVirtualGameWidget::Resizable()
{
	return POINT{ 1, 1 };
}

ResizableVirtualGameWidget *ResizableVirtualGameWidget::SetBorder(int border)
{
	this->border = border;
	return this;
}

AbstractGameWidget::AbstractGameWidget() : drawBounds(false), bgColor(255, 255, 255, 0)
{
}

AbstractGameWidget::~AbstractGameWidget()
{
}

AbstractGameWidget *AbstractGameWidget::SetBackground(COLOR color)
{
	bgColor = color;
	return this;
}

AbstractGameWidget *AbstractGameWidget::EnableDrawBounds(bool enable)
{
	drawBounds = enable;
	return this;
}

GameWidget::GameWidget() : AbstractGameWidget()
{
}

GameWidget::~GameWidget()
{
}

void GameWidget::DoPaint(RECT r)
{
	auto const ge = GameEngine::GetSingleton();
	if (bgColor.alpha)
	{
		COLOR bef = ge->GetColor();
		ge->SetColor(bgColor);
		ge->FillRect(outerbounds);
		ge->SetColor(bef);
	}

	Draw(r);

	if (drawBounds)
	{
		ge->DrawRect(outerbounds);
	}
}

void GameWidget::DoTick(double deltaTime)
{
	Tick(deltaTime);
}

void GameWidget::CalculateBounds()
{
	innerbounds = RECT{ outerbounds.left + border, outerbounds.top + border, outerbounds.right - border, outerbounds.bottom - border };
	ApplyBounds();
}

miniSizingTip_t GameWidget::GetSizingTip(int fontSizeTip, int spacingTip)
{
	miniSizingTip_t tip;
	if (fontSizeTip <= 0)
	{
		auto *const ge = GameEngine::GetSingleton();
		tip.fontSize = int(ge->GetFont()->GetTextFormat()->GetFontSize());
	}
	else
		tip.fontSize = fontSizeTip;

	if (spacingTip < 0)
		tip.spacing = 6;
	else
		tip.spacing = spacingTip;

	tip.txtHeight = tip.fontSize + 2 * tip.spacing;
	tip.dy = tip.txtHeight + tip.spacing;

	return tip;
}

txtWidthTip_t GameWidget::GetTxtWidthTip(const miniSizingTip_t &tip, int width, int nbColumns)
{
	txtWidthTip_t wtip;
	wtip.txtWidth = (width - (nbColumns - 1) * tip.spacing) / nbColumns;
	wtip.dx = wtip.txtWidth + tip.spacing;
	return wtip;
}
