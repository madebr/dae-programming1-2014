#pragma once

#include <GameWidget.h>

#include "MethodsApi.h"
class METHODSDLL_API SharedSprite
{
public:
	SharedSprite(HINSTANCE hInstance, unsigned resource, 
		unsigned cols, unsigned rows);
	~SharedSprite();
	void Paint(POINT p, unsigned i);
	POINT GetSize();
	void SetTransparencyColor(COLOR c);
	unsigned GetNbFrames();
private:
	Bitmap m_bmp;
	unsigned m_cols, m_rows;
};

#include <memory>

class METHODSDLL_API Sprite :
	public GameWidget
{
public:
	Sprite(std::shared_ptr<SharedSprite> sharedSprite, unsigned loop, double t0);
	virtual ~Sprite();
private:
	virtual void ApplyBounds() override;
	virtual void Tick(double deltaTime) override;
	virtual void Draw(RECT r) override;
protected:
	virtual POINT SizeHint(POINT sizehint) override;
	virtual POINT Resizable() override;
private:
#pragma warning(push)
#pragma warning(disable:4251)
	std::shared_ptr<SharedSprite> m_sharedSprite;
#pragma warning(pop)
	unsigned m_loop;
	double m_t;
};
