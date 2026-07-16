#pragma once

#include "ImprovedDaeEngine.h"

#include "GameEngine.h"

typedef struct DAEDLL_API
{
	int txtWidth;
	int dx;
} txtWidthTip_t;

typedef struct DAEDLL_API
{
	int fontSize;
	int spacing;
	int txtHeight;
	int dy;
} miniSizingTip_t;

class DAEDLL_API VirtualGameWidget
{
public:
	virtual void DoPaint(RECT r) = 0;
	virtual void DoTick(double deltaTime) = 0;
	virtual void CalculateBounds() = 0;
};

class DAEDLL_API ResizableVirtualGameWidget : public virtual VirtualGameWidget
{
public:
	ResizableVirtualGameWidget();
	virtual ~ResizableVirtualGameWidget();

	ResizableVirtualGameWidget *SetOuterBounds(RECT r);
	ResizableVirtualGameWidget *SetOuterBounds(POINT pos, POINT size);
	int GetInnerBoundsHeight() const;
	int GetInnerBoundsWidth() const;
	POINT GetCenter() const;
	RECT GetOuterBounds() const;

	ResizableVirtualGameWidget *SetBorder(int border);

	virtual POINT SizeHint(POINT size = POINT{ -1, -1 }) = 0;
	virtual POINT Resizable();
protected:
	RECT innerbounds;
	RECT outerbounds;
	int border;
};

class DAEDLL_API AbstractGameWidget : public virtual ResizableVirtualGameWidget
{
public:
	AbstractGameWidget();
	virtual ~AbstractGameWidget();
	AbstractGameWidget *SetBackground(COLOR color);
	AbstractGameWidget *EnableDrawBounds(bool enable = true);
protected:
	COLOR bgColor;
	bool drawBounds;
};

class DAEDLL_API GameWidget : public virtual AbstractGameWidget
{
public:
	GameWidget();
	virtual ~GameWidget();

	virtual void CalculateBounds() override;
	virtual void DoPaint(RECT r) override;
	virtual void DoTick(double deltaTime) override;

	virtual void Draw(RECT r) = 0;
	static miniSizingTip_t GetSizingTip(int fontSizeTip = -1, int spacingTip = -1);
	static txtWidthTip_t GetTxtWidthTip(const miniSizingTip_t &tip, int width, int nbColumns = 2);
protected:
	virtual void ApplyBounds() = 0;

	virtual void Tick(double deltaTime) = 0;
};
