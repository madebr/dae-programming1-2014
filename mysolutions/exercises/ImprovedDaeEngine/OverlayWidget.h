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

class DAEDLL_API OverlayWidget :
	public GameWidget
{
public:
public:
	OverlayWidget();
	virtual ~OverlayWidget();
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
	POINT Resizable() override;
	void AppendGameWidget(GameWidget *gw);
	void SetBackGroundBitmap(Bitmap *bmp);
private:
protected:
	POINT SizeHint(POINT sizehint) override;
	void ApplyBounds() override;
private:
	Bitmap *m_bmp;
#pragma warning(push)
#pragma warning(disable:4251)
	std::vector<GameWidget *> m_overlays;
#pragma warning(pop)
};
