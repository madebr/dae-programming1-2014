#pragma once
#include "GameWidget.h"

#include "IterationsApi.h"

#include <vector>

struct lookup
{
	String title;
	String(*func)(int);
};

class ITERATIONSDLL_API LUT :
	public GameWidget
{
public:
	virtual ~LUT();
private:
	void ApplyBounds() override;
	void Tick(double deltaTime) override;
	void Draw(RECT r) override;
protected:
	LUT();
	POINT SizeHint(POINT sizehint) override;
	void setLookups(const std::vector<lookup> &lookups);
	void setRange(int from, int to, int step);
private:
	int m_from, m_to, m_step;
#pragma warning(push)
#pragma warning(disable:4251)
	std::vector<lookup> m_lookups;
#pragma warning(pop)
};

class ITERATIONSDLL_API AlphabetLUT : public LUT
{
public:
	AlphabetLUT();
	virtual ~AlphabetLUT();
};

class ITERATIONSDLL_API CosSineLUT : public LUT
{
public:
	CosSineLUT();
	virtual ~CosSineLUT();
};