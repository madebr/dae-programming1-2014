#pragma once
#include "GameWidget.h"

#include <vector>

class DAEDLL_API GameWidgetContainer : public virtual VirtualGameWidget
{
public:
	GameWidgetContainer();
	virtual ~GameWidgetContainer();
private:
public:
	ResizableVirtualGameWidget *AppendGameWidget(ResizableVirtualGameWidget *widget);
	virtual void CalculateBounds() override;
	virtual void DoPaint(RECT r) override;
	virtual void DoTick(double deltaTime) override;
	virtual POINT getMaxBounds();
protected:
#pragma warning(push)
#pragma warning(disable:4251)
	std::vector<ResizableVirtualGameWidget *> widgets;
#pragma warning(pop)
private:
	GameWidgetContainer(const GameWidgetContainer &) = delete;
	GameWidgetContainer &operator=(const GameWidgetContainer &) = delete;
};

#pragma warning(push)
#pragma warning(disable:4250)

class DAEDLL_API GameWidgetLayout : public virtual GameWidgetContainer, public virtual ResizableVirtualGameWidget
{
public:
	GameWidgetLayout();
	virtual ~GameWidgetLayout();
	virtual POINT Resizable() override;
public:
	GameWidgetLayout *SetInnerBorder(int innerborder);
protected:
	int innerborder;
};

class DAEDLL_API HVBaseGameWidgetLayout : public virtual GameWidgetLayout
{
protected:
	unsigned long DIM;
	HVBaseGameWidgetLayout(unsigned dim);
protected:
	virtual void CalculateBounds() override;
	virtual POINT SizeHint(POINT size = POINT{ -1, -1 }) override;

};

class DAEDLL_API HGameWidgetLayout : public HVBaseGameWidgetLayout
{
public:
	HGameWidgetLayout();
};

class DAEDLL_API VGameWidgetLayout : public HVBaseGameWidgetLayout
{
public:
	VGameWidgetLayout();
};

#pragma warning(pop)
