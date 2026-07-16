#pragma once
#include "GameWidget.h"

#include <map>
#include <string>

#include "ExploreApi.h"

class EXPLOREDLL_API ColumnChart :
	public GameWidget
{
public:
	ColumnChart();
	ColumnChart(const std::map<std::string, unsigned> &data);
	virtual ~ColumnChart();
	virtual POINT Resizable() override;
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
#pragma warning(push)
#pragma warning(disable:4251)
	std::map<std::string, unsigned> m_data;
#pragma warning(pop)
protected:
	virtual POINT SizeHint(POINT sizehint) override;
};
