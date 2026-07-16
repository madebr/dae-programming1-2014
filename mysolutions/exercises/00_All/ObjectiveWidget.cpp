#include "ObjectiveWidget.h"

ObjectiveWidget::ObjectiveWidget(All *all, String objective, String dllStr) :
m_button(objective), m_dll(dllStr), m_all(all)
{
}

ObjectiveWidget::~ObjectiveWidget()
{
}

void ObjectiveWidget::SetEnabled(bool enable)
{
	m_button.SetEnabled(enable);
}

void ObjectiveWidget::ApplyBounds()
{
	m_button.SetBounds(innerbounds.left, innerbounds.top, GetInnerBoundsWidth(), GetInnerBoundsHeight());
}

void ObjectiveWidget::Tick(double deltaTime)
{
	if (m_button.IsPressed())
	{
		m_all->StartDll(m_dll);
	}
}

void ObjectiveWidget::Draw(RECT r)
{
}

POINT ObjectiveWidget::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x = std::max(res.x, sizehint.x);

	res.y = std::max(res.y, sizehint.y);

	return res;
}
