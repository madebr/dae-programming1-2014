#include "Sierpinski.h"


Sierpinski::Sierpinski()
{
}

Sierpinski::~Sierpinski()
{
}

void Sierpinski::ApplyBounds()
{

}

void Sierpinski::Tick(double deltaTime)
{

}

#define ENDWIDTH 10

#define AVG(P,Q,member) ((P. member + Q. member) / 2)
#define HALF(P, Q) {AVG(P,Q,x), AVG(P,Q,y)}

void Sierpinski::DrawTriangle(const POINT &leftRef, const POINT &centerRef, const POINT &rightRef)
{
	if ((rightRef.x - leftRef.x) < ENDWIDTH)
	{
		auto *const ge = GameEngine::GetSingleton();
		ge->DrawLine(leftRef, centerRef);
		ge->DrawLine(leftRef, rightRef);
		ge->DrawLine(centerRef, rightRef);
		m_counter++;
		return;
	}
	POINT midLeft = HALF(leftRef, centerRef);
	POINT midRight = HALF(centerRef, rightRef);
	POINT midBottom = HALF(leftRef, rightRef);
	DrawTriangle(leftRef, midLeft, midBottom);
	DrawTriangle(midLeft, centerRef, midRight);
	DrawTriangle(midBottom, midRight, rightRef);
}

void Sierpinski::Draw(RECT r)
{
	m_counter = 0;
	DrawTriangle(POINT{ innerbounds.left, innerbounds.bottom },
		POINT{ (innerbounds.left + innerbounds.right) / 2, innerbounds.top },
		POINT{ innerbounds.right, innerbounds.bottom });
	GameEngine::GetSingleton()->DrawString(String("Number of triangles: ") + String(m_counter), innerbounds.left, innerbounds.top);
}

POINT Sierpinski::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x = std::max(res.x, sizehint.x);

	res.y = std::max(res.y, sizehint.y);
	return res;
}
