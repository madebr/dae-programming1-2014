#include "WordReverse.h"


WordReverse::WordReverse() : m_input(), m_reversedString()
{
}

WordReverse::~WordReverse()
{
}

void WordReverse::ApplyBounds()
{
	auto tip = GetSizingTip();
	m_input.SetBounds(innerbounds.left, innerbounds.top + tip.dy, GetInnerBoundsWidth(), tip.txtHeight);
}

void WordReverse::Tick(double deltaTime)
{
	if (m_input.IsEntered())
	{
		String in = m_input.GetText();
		unsigned nb = in.Length();
		auto *buffer = new TCHAR[nb + 1];
		buffer[nb] = 0;
		for (unsigned i = 0; i < nb; ++i)
			buffer[nb - i - 1] = in.At(i);
		m_reversedString = String(buffer);
		delete[] buffer;
	}
}

void WordReverse::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();

	auto tip = GetSizingTip();
	int x = innerbounds.left + tip.spacing, y = innerbounds.top;

	ge->DrawString(String("REVERSE THE WORD"), x, y);

	ge->DrawString(m_reversedString, x, y + 2 * tip.dy);

}

POINT WordReverse::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += 100;
	res.x = std::max(res.x, sizehint.x);

	res.y += 3 * tip.dy - tip.spacing;
	res.y = std::max(res.y, sizehint.y);
	return res;
}
