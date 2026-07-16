#include "ChangeColorMouse.h"


ChangeColorMouse::ChangeColorMouse() : color{0, 0, 0}
{
}


ChangeColorMouse::~ChangeColorMouse()
{
}

void ChangeColorMouse::ApplyBounds()
{
}

void ChangeColorMouse::Tick(double deltaTime)
{
	const int timefactor = 900;
	auto *const ge = GameEngine::GetSingleton();

	if (ge->IsMouseButtonDown(VK_LBUTTON))
		color.red += static_cast<unsigned char>(timefactor * deltaTime);
	
	if (ge->IsMouseButtonDown(VK_MBUTTON))
		color.green += static_cast<unsigned char>(timefactor * deltaTime);
	
	if (ge->IsMouseButtonDown(VK_RBUTTON))
		color.blue += static_cast<unsigned char>(timefactor * deltaTime);
}

static inline unsigned char projectC(unsigned char val)
{
	unsigned int v = val;
	v *= 2;
	v = v > 255 ? 510 - v : v;
	return v;
}

static inline COLOR projectColor(COLOR c)
{
	return COLOR{projectC(c.red), projectC(c.green), projectC(c.blue)};
}

void ChangeColorMouse::Draw(RECT r)
{
	auto tip = GetSizingTip();
	auto *const ge = GameEngine::GetSingleton();

	COLOR def = ge->GetColor();

	ge->SetColor(COLOR{ 200, 200, 200 });
	ge->FillRect(innerbounds.left, innerbounds.top, innerbounds.right, innerbounds.top + tip.txtHeight);

	COLOR c = projectColor(color);
	ge->SetColor(c);
	ge->FillRect(innerbounds.left, innerbounds.top + tip.dy, innerbounds.right, innerbounds.bottom);

	ge->SetColor(def);

	String str = String("Click the mouse (") +
		String(c.red) + String(",") +
		String(c.green) + String(",") +
		String(c.blue) + String(")");
	ge->DrawString(str, innerbounds.left + tip.spacing, innerbounds.top + tip.spacing);
}

POINT ChangeColorMouse::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	res.x += 200;
	res.x = std::max(res.x, sizehint.x);

	auto tip = GetSizingTip();
	res.y += 2 * tip.dy - tip.spacing;
	res.y = std::max(sizehint.y, res.y);
	return res;
}
