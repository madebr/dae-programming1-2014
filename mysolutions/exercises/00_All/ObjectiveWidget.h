#pragma once

#include "GameWidget.h"

#include "All.h"


class ObjectiveWidget :
	public GameWidget
{
public:
	ObjectiveWidget(All *all, String objective, String dllStr);
	virtual ~ObjectiveWidget();
	void SetEnabled(bool enable);
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
private:
	Button m_button;
	String m_dll;
	All *m_all;
};
