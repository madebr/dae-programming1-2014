#include "TxtWidget.h"


TxtWidget::TxtWidget(String txt) : m_txt(txt), m_orientation(CC)
{
}

TxtWidget::~TxtWidget()
{
}

void TxtWidget::ApplyBounds()
{

}

void TxtWidget::setOrientation(orientation orient)
{
	m_orientation = orient;
}

void TxtWidget::Tick(double deltaTime)
{

}

String *TxtWidget::getText()
{
	return &m_txt;
}

void TxtWidget::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
	POINT txt_size = m_txt.DrawSize();
	int x;
	switch (m_orientation & HMASK)
	{
	case HLEFT: x = innerbounds.left; break;
	case HRIGHT: x = innerbounds.right - txt_size.x; break;
	default:
	case HCENTER: x = innerbounds.left + (GetInnerBoundsWidth() - txt_size.x) / 2; break;
	}
	int y;
	switch (m_orientation & VMASK)
	{
	case VUP: y = innerbounds.top; break;
	case VDOWN: y = innerbounds.bottom - txt_size.y; break;
	default:
	case VCENTER: y = innerbounds.top + (GetInnerBoundsHeight() - txt_size.y) / 2; break;
	}
	ge->DrawString(m_txt, x, y, innerbounds.right, innerbounds.bottom);
}

POINT TxtWidget::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	POINT txt_size = m_txt.DrawSize();

	res.x += txt_size.x;
	res.x = std::max(res.x, sizehint.x);

	res.y += txt_size.y;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
