#pragma once
#include "GameWidget.h"
#include "SelectionsApi.h"

class SelectionsHome2;

class SELECTIONSDLL_API Bomb :
	public GameWidget
{
public:
	Bomb(SelectionsHome2 *parent = nullptr);
	~Bomb();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	POINT SizeHint(POINT sizehint) override;
public:
	void Detonate();
	void DetonateParent();
private:
	bool busy;
	int pos;
	SelectionsHome2 *m_parent;
};
