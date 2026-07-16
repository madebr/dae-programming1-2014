#pragma once
#include "GameWidget.h"

#include "ExploreApi.h"

#include <vector>

class EXPLOREDLL_API ColorChart :
	public GameWidget
{
public:
	ColorChart();
	virtual ~ColorChart();
	virtual POINT Resizable() override;
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
#pragma warning(push)
#pragma warning(disable:4251)
	std::vector<COLOR> m_colors;
#pragma warning(pop)
protected:
	virtual POINT SizeHint(POINT sizehint) override;
};
