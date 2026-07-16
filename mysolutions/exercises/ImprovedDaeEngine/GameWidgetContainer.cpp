#include "GameWidgetContainer.h"

#include <algorithm>

GameWidgetContainer::GameWidgetContainer() : widgets()
{
}

GameWidgetContainer::~GameWidgetContainer()
{
	for (auto *w : widgets)
		delete w;
}

void GameWidgetContainer::CalculateBounds()
{
	for (auto *w : widgets)
		w->CalculateBounds();
}

ResizableVirtualGameWidget *GameWidgetContainer::AppendGameWidget(ResizableVirtualGameWidget *widget)
{
	if (widget)
		widgets.push_back(widget);
	return widget;
}


void GameWidgetContainer::DoTick(double deltaTime)
{
	for (auto *w : widgets)
		w->DoTick(deltaTime);
}

void GameWidgetContainer::DoPaint(RECT r)
{
	for (auto *w : widgets)
		w->DoPaint(r);
}

POINT GameWidgetContainer::getMaxBounds()
{
	POINT res{ 0, 0 };
	for (auto *w : widgets) {
		POINT h = w->SizeHint();
		res.x = std::max(res.x, h.x);
		res.y = std::max(res.y, h.y);
	}
	return res;
}

GameWidgetLayout::GameWidgetLayout() : GameWidgetContainer(), innerborder(0)
{

}

GameWidgetLayout::~GameWidgetLayout()
{
	//GameWidgetContainer::~GameWidgetContainer();
	//ResizableVirtualGameWidget::~ResizableVirtualGameWidget();
}

GameWidgetLayout *GameWidgetLayout::SetInnerBorder(int innerborder)
{
	this->innerborder = innerborder;
	return this;
}

union RECT_UNION
{
	RECT r;
	LONG d[4];
};

union POINT_UNION
{
	POINT p;
	LONG d[2];
};

POINT GameWidgetLayout::Resizable()
{
	POINT resizable{ 0, 0 };
	for (auto w : widgets)
	{
		POINT r = w->Resizable();
		resizable.x |= r.x;
		resizable.y |= r.y;
	}
	return resizable;
}

HVBaseGameWidgetLayout::HVBaseGameWidgetLayout(unsigned dim) : DIM(dim)
{

}

POINT HVBaseGameWidgetLayout::SizeHint(POINT h)
{
	POINT_UNION hint;
	hint.p = h;

	POINT_UNION res;
	res.p = ResizableVirtualGameWidget::SizeHint(hint.p);

	POINT_UNION tmpSize;

	POINT_UNION resizable;
	resizable.p = POINT{ 0, 0 };

	int maxOtherDim = 0;
	for (auto w : widgets)
	{
		tmpSize.d[DIM] = -1;
		tmpSize.d[1 - DIM] = hint.d[1 - DIM];
		POINT_UNION w_sh;
		w_sh.p = w->SizeHint(tmpSize.p);
		POINT_UNION w_resizable;
		w_resizable.p = w->Resizable();
		if (w_resizable.d[DIM])
			resizable.d[DIM] = true;
		if (w_resizable.d[1-DIM])
			resizable.d[1-DIM] = true;
		res.d[DIM] += w_sh.d[DIM] + innerborder;
		maxOtherDim = std::max(maxOtherDim, static_cast<int>(w_sh.d[1 - DIM]));
	}

	if (widgets.size() > 1)
		res.d[DIM] -= innerborder;

	if (resizable.d[DIM])
		res.d[DIM] = std::max(res.d[DIM], hint.d[DIM]);
	//if (resizable.d[1-DIM])
	res.d[1 - DIM] += maxOtherDim;

	return res.p;
}

void HVBaseGameWidgetLayout::CalculateBounds()
{
	RECT_UNION ob;
	ob.r = outerbounds;

	const int nbInnerborder = widgets.size() > 1 ? widgets.size() - 1 : 0;

	int maxOtherDim = ob.d[3 - DIM] - ob.d[1 - DIM] - 2 * border;
	int minDimSize = 0;
	int resizableDim = 0;

	POINT_UNION sizeHint;
	sizeHint.d[DIM] = -1;
	sizeHint.d[1 - DIM] = maxOtherDim;

	for (auto w : widgets)
	{
		POINT_UNION w_sh;
		w_sh.p = w->SizeHint(sizeHint.p);
		if (!w_sh.d[DIM]) w_sh.d[DIM] = 1;
		w_sh.p.x = std::max(static_cast<int>(w_sh.p.x), 1);
		w_sh.p.y = std::max(static_cast<int>(w_sh.p.y), 1);
		maxOtherDim = std::max(maxOtherDim, static_cast<int>(w_sh.d[1 - DIM]));
		sizeHint.d[1 - DIM] = maxOtherDim;
		minDimSize += w_sh.d[DIM];
		POINT_UNION w_resizable;
		w_resizable.p = w->Resizable();
		if (w_resizable.d[DIM])
			resizableDim += w_sh.d[DIM];
	}

	int targetDimSize = (ob.d[DIM + 2] - ob.d[DIM] - 2 * border) - nbInnerborder * innerborder;
	if (targetDimSize < minDimSize)
		targetDimSize = minDimSize;

	int targetResizableDim = targetDimSize - minDimSize + resizableDim;

	POINT_UNION pos;
	pos.p = POINT{ ob.r.left + border, ob.r.top + border };

	for (auto w : widgets)
	{
		POINT_UNION widgetSize;
		sizeHint.d[DIM] = -1;
		sizeHint.d[1 - DIM] = maxOtherDim;
		widgetSize.p = w->SizeHint(sizeHint.p);
		if (!widgetSize.d[DIM]) widgetSize.d[DIM] = 1;

		POINT_UNION w_resizable;
		w_resizable.p = w->Resizable();

		//Stretch along dim
		if (w_resizable.d[DIM])
			widgetSize.d[DIM] = resizableDim ? widgetSize.d[DIM] * targetResizableDim / resizableDim : resizableDim;

		if (w_resizable.d[1 - DIM])
			widgetSize.d[1 - DIM] = maxOtherDim;

		w->SetOuterBounds(pos.p, widgetSize.p);
		pos.d[DIM] += widgetSize.d[DIM] + innerborder;
	}
#if 1
	if ((widgets.size() > 1) && ((targetDimSize + 2 * border) < (ob.d[DIM+2] - ob.d[DIM])))
	{
		auto *lw = widgets.back();
		POINT_UNION lw_resizable;
		lw_resizable.p = lw->Resizable();
		if (lw_resizable.d[DIM])
		{
			RECT_UNION lw_ob;
			lw_ob.r = lw->GetOuterBounds();
			lw_ob.d[DIM + 2] = ob.d[DIM + 2] - border;
			lw->SetOuterBounds(lw_ob.r);
		}
	}
#endif

	for (auto w : widgets)
		w->CalculateBounds();

	sizeHint.d[DIM] = targetDimSize + nbInnerborder * innerborder;

	innerbounds = RECT{ outerbounds.left + border, outerbounds.top + border, outerbounds.left + border + sizeHint.p.x, outerbounds.top + border + sizeHint.p.y };
	outerbounds = RECT{ outerbounds.left, outerbounds.top, innerbounds.right + border, innerbounds.bottom + border };
}

HGameWidgetLayout::HGameWidgetLayout() : HVBaseGameWidgetLayout(0)
{
}

VGameWidgetLayout::VGameWidgetLayout() : HVBaseGameWidgetLayout(1)
{
}
