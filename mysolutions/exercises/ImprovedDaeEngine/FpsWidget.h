#pragma once
#include "GameWidget.h"

#include <vector>

class DAEDLL_API FpsWidget :
	public GameWidget
{
private:
	struct sample
	{
		unsigned x;
		unsigned y;
		double time;
	};
public:
	FpsWidget(unsigned xmax = 5, double ymax = 0.03);
	~FpsWidget();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;

	void DrawDb(const std::vector<sample> &db) const;
#pragma warning(push)
#pragma warning(disable:4251)
	std::vector<sample> db1, db2;
#pragma warning(pop)
	unsigned xmax;
	double ymax;
protected:
	POINT SizeHint(POINT sizehint) override;
};
