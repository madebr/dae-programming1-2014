#pragma once
#include "GameWidget.h"

#define HLEFT   0x01
#define HRIGHT  0x02
#define HCENTER 0x03
#define HMASK   0x03
#define VUP		0x04
#define VDOWN   0x08
#define VCENTER 0x0c
#define VMASK   0x0c

class DAEDLL_API TxtWidget :
	public GameWidget
{
public:
	enum orientation
	{
		LU = HLEFT | VUP,
		LC = HLEFT | VCENTER,
		LD = HLEFT | VDOWN,
		CU = HCENTER | VUP,
		CC = HCENTER | VCENTER,
		CD = HCENTER | VDOWN,
		RU = HRIGHT | VUP,
		RC = HRIGHT | VCENTER,
		RD = HRIGHT | VDOWN,
	};
public:
	TxtWidget(String txt);
	virtual ~TxtWidget();
	void setOrientation(orientation orient);
	String *getText();
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
private:
protected:
	POINT SizeHint(POINT sizehint) override;
	void ApplyBounds() override;
private:
	String m_txt;
	orientation m_orientation;
};
