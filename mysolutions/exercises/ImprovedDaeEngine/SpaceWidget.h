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

class DAEDLL_API SpaceWidget :
	public GameWidget
{
public:
public:
	SpaceWidget(unsigned minx, unsigned miny, bool resx, bool resy);
	virtual ~SpaceWidget();
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
	POINT Resizable() override;
private:
protected:
	POINT SizeHint(POINT sizehint) override;
	void ApplyBounds() override;
private:
	unsigned m_minx, m_miny;
	bool m_resx, m_resy;
};
