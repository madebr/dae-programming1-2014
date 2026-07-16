#pragma once
#include "GameWidget.h"

#include "ExploreApi.h"

#include <stdint.h>

class EXPLOREDLL_API TrafficLight :
	public GameWidget
{
public:
	TrafficLight(bool green, bool orange, bool red);
	virtual ~TrafficLight();
	virtual POINT Resizable() override;
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
	uint8_t m_active;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
};
