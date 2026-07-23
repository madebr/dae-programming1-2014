#include "Sprite.h"


SharedSprite::SharedSprite(HINSTANCE hInstance, unsigned resourceID, unsigned cols, unsigned rows) : 
m_bmp(hInstance, resourceID), m_cols(cols), m_rows(rows)
{

}


SharedSprite::~SharedSprite()
{
}


void SharedSprite::SetTransparencyColor(COLOR c)
{
	m_bmp.SetTransparencyColor(c);
}

void SharedSprite::Paint(POINT p, unsigned i)
{
	unsigned ci = i % m_cols;
	unsigned ri = (i / m_cols) % m_rows;

	auto w = m_bmp.GetWidth();
	auto h = m_bmp.GetHeight();

	auto sw = w / m_cols;
	auto sh = h / m_rows;

	RECT r;
	r.left = ci * sw;
	r.right = r.left + sw;
	r.top = ri * sh;
	r.bottom = r.top + sh;

	auto *const ge = GameEngine::GetSingleton();
	ge->DrawBitmap(&m_bmp, p.x, p.y, r);
}

POINT SharedSprite::GetSize()
{
	return POINT{ static_cast<LONG>(m_bmp.GetWidth() / m_cols), static_cast<LONG>(m_bmp.GetHeight() / m_rows) };
}

unsigned SharedSprite::GetNbFrames()
{
	return m_cols * m_rows;
}

Sprite::Sprite(std::shared_ptr<SharedSprite> sharedSprite, unsigned loop, double t0) :
m_sharedSprite(sharedSprite), m_loop(loop), m_t(t0)
{
}

Sprite::~Sprite()
{
}

void Sprite::ApplyBounds()
{

}

void Sprite::Tick(double deltaTime)
{
	m_t += deltaTime;
	while (m_t > m_loop)
		m_t -= m_loop;
}

void Sprite::Draw(RECT)
{
	unsigned iSprite = static_cast<unsigned>(m_t * m_sharedSprite->GetNbFrames() / m_loop);
	m_sharedSprite->Paint(POINT{ innerbounds.left, innerbounds.top }, iSprite);
}

POINT Sprite::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);

	POINT s = m_sharedSprite->GetSize();

	res.x += s.x;

	res.y += s.y;

	return res;
}

POINT Sprite::Resizable()
{
	return POINT{ 0, 0 };
}
