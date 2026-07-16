#include "FpsWidget.h"


FpsWidget::FpsWidget(unsigned xmax, double ymax) : db1(), db2(), xmax(xmax), ymax(ymax)
{
	db1.push_back(sample{ 0, 0 });
}


FpsWidget::~FpsWidget()
{
}


void FpsWidget::ApplyBounds()
{

}

void FpsWidget::Tick(double deltaTime)
{
	// db is the current working db
	sample last = db1.back();

	double newTime = last.time + deltaTime;
	unsigned y = unsigned(deltaTime * GetInnerBoundsHeight() / ymax);

	unsigned x = unsigned(newTime * GetInnerBoundsWidth() / xmax);
	if (newTime > xmax) {
		// Increase the capacity of the database to the maximum history
		size_t cap = std::max(db1.capacity(), db2.capacity());
		cap = std::max(cap, db1.size());
		db1.reserve(cap);
		db2.reserve(cap);
		// Swap db1 and db2 so db1 becomes the new working db
		db1.swap(db2);
		// Empty db1 (working db)
		db1.clear();

		x %= GetInnerBoundsWidth();
		double tmp = ymax;
		newTime = modf(newTime, &tmp);
	}
	sample next{ x, y, newTime };
	db1.push_back(next);
}

void FpsWidget::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();

	COLOR bef = ge->GetColor();

	ge->SetColor(COLOR{ 200, 200, 200 });
	for (unsigned i = 1; i < xmax; ++i)
		ge->DrawLine(innerbounds.left + i * GetInnerBoundsWidth() / xmax, innerbounds.top, innerbounds.left + i * GetInnerBoundsWidth() / xmax, innerbounds.bottom);

	ge->SetColor(COLOR{ 150, 150, 150 });
	DrawDb(db2);
	ge->SetColor(COLOR{ 0, 0, 0 });
	DrawDb(db1);

	ge->SetColor(COLOR{ 255, 0, 0 });
	int lsX = db1.back().x;
	ge->DrawLine(innerbounds.left + lsX, outerbounds.top, innerbounds.left + lsX, outerbounds.bottom);

	ge->SetColor(bef);
}

void FpsWidget::DrawDb(const std::vector<sample> &db) const
{
	if (db.size() < 2)
		return;
	auto *const ge = GameEngine::GetSingleton();
	POINT ref{ innerbounds.left, innerbounds.bottom };

	auto it = db.begin();
	sample ls = *it;
	int lsX = ref.x + ls.x, lsY = ref.y - ls.y;
	for (++it; it != db.end(); it++)
	{
		auto ns = *it;
		int nsX = ref.x + ns.x, nsY = ref.y - ns.y;
		ge->DrawLine(lsX, lsY, nsX, nsY);
		ls = ns; lsX = nsX; lsY = nsY;
	}
}

POINT FpsWidget::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += 50 * xmax;
	res.x = std::max(res.x, sizehint.x);

	res.y += 50;
	res.y = std::max(res.y, sizehint.y);

	return res;
}
