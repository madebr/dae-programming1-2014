#include "DrawLinearGradient.h"


DrawLinearGradient::DrawLinearGradient(unsigned wx, unsigned wy, COLOR c1, COLOR c2) :
m_c1(c1), m_c2(c2)
{
	m_size = POINT{ static_cast<LONG>(wx), static_cast<LONG>(wy) };
}

DrawLinearGradient::~DrawLinearGradient()
{
}

void DrawLinearGradient::ApplyBounds()
{

}

void DrawLinearGradient::Tick(double deltaTime)
{

}

#define DELTA_ATTR(C1, C2, attribute) (C2. attribute - C1. attribute)
#define DELTA_COLOR(C1, C2, WIDTH) {DELTA_ATTR(C1, C2, red) / static_cast<double>(WIDTH), \
				DELTA_ATTR(C1, C2, green) / static_cast<double>(WIDTH), \
				DELTA_ATTR(C1, C2, blue) / static_cast<double>(WIDTH), \
				DELTA_ATTR(C1, C2, alpha) / static_cast<double>(WIDTH)}

void DrawLinearGradient::Draw(RECT)
{
	unsigned w = GetInnerBoundsWidth();
	double dc[4] = DELTA_COLOR(m_c1, m_c2, w);

	auto *const ge = GameEngine::GetSingleton();

	int x = innerbounds.left;
	for (double cumColor[4] = { static_cast<double>(m_c1.red), static_cast<double>(m_c1.green), static_cast<double>(m_c1.blue), static_cast<double>(m_c1.alpha) }; x < innerbounds.right; x++, cumColor[0] += dc[0], cumColor[1] += dc[1], cumColor[2] += dc[2], cumColor[3] += dc[3])
	{
		ge->SetColor(COLOR(static_cast<unsigned char>(cumColor[0]), static_cast<unsigned char>(cumColor[1]), static_cast<unsigned char>(cumColor[2]), static_cast<unsigned char>(cumColor[3])));
		ge->DrawLine(x, innerbounds.top, x, innerbounds.bottom);
	}
}

POINT DrawLinearGradient::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	res.x += m_size.x;

	res.y += m_size.y;
	return res;
}

POINT DrawLinearGradient::Resizable()
{
	return POINT{ 0, 0 };
}
