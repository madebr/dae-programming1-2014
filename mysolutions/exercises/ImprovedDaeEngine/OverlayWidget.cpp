#include "OverlayWidget.h"

OverlayWidget::OverlayWidget() :
m_overlays(),
m_bmp(nullptr)
{
}

OverlayWidget::~OverlayWidget()
{
	for (auto *w : m_overlays)
		delete w;
	delete m_bmp;
}

void OverlayWidget::AppendGameWidget(GameWidget *gw)
{
	m_overlays.push_back(gw);
}

void OverlayWidget::ApplyBounds()
{
	auto c = GetCenter();
	for (auto *w : m_overlays)
	{
		auto w_sh = w->SizeHint();
		auto w_res = w->Resizable();
		RECT r;
		if (w_res.x)
		{
			r.left = outerbounds.left;
			r.right = outerbounds.right;
		}
		else {
			r.left = c.x - w_sh.x / 2;
			r.right = r.left + w_sh.x;
		}
		if (w_res.y)
		{
			r.top = outerbounds.top;
			r.bottom = outerbounds.bottom;
		}
		else {
			r.top = c.y - w_sh.y / 2;
			r.bottom = r.top + w_sh.y;
		}
		w->SetOuterBounds(r);
		w->CalculateBounds();
	}
}

void OverlayWidget::Tick(double deltaTime)
{
	for (auto *w : m_overlays)
		w->DoTick(deltaTime);
}

void OverlayWidget::Draw(RECT r)
{
	if (m_bmp)
		GameEngine::GetSingleton()->DrawBitmap(m_bmp, innerbounds.left, innerbounds.top);
	for (auto *w : m_overlays)
		w->DoPaint(r);
}

void OverlayWidget::SetBackGroundBitmap(Bitmap *bmp)
{
	if (m_bmp)
		delete m_bmp;
	m_bmp = bmp;
}

POINT OverlayWidget::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	for (auto *w : m_overlays)
	{
		auto sh = w->SizeHint();

		res.x = std::max(res.x, sh.x);

		res.y = std::max(res.y, sh.y);
	}
	auto r = Resizable();
	if (r.x)
		res.x = std::max(res.x, sizehint.x);
	if (r.y)
		res.y = std::max(res.y, sizehint.y);
	return res;
}

POINT OverlayWidget::Resizable()
{
	POINT r{ 0, 0 };
	for (auto *w : m_overlays)
	{
		auto sh = w->Resizable();

		r.x |= sh.x;
		r.y |= sh.y;
	}
	return r;
}
