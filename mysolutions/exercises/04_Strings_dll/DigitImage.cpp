#include "DigitImage.h"

#include "StringsResource.h"

#include "Strings.h"

#define BMP_TILESIZE 25

DigitImage::DigitImage() : bmpDigits(GetStringsHinstance(), IDB_DIGITS), digitOffset(-1), txtDigitToImage(LTBValType::LIMITINTEGER)
{
}

DigitImage::~DigitImage()
{
}

void DigitImage::Tick(double deltaTime)
{
	if (txtDigitToImage.IsEntered())
	{
		String txt = txtDigitToImage.GetText();
		if (txt.Length() == 0)
		{
			digitOffset = -1;
			return;
		}
		const TCHAR c = txt.At(0);
		int val;
		if (c >= '0' && c <= '9')
			val = c - '0';
		else
		{
			digitOffset = -1;
			return;
		}
		digitOffset = val * BMP_TILESIZE;
	}
}

void DigitImage::Draw(RECT r)
{
	GameEngine *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	int x = innerbounds.left, y = innerbounds.top + tip.spacing;
	ge->DrawString(String("Digit to image"), x, y);
	if (digitOffset >= 0)
	{
		int x = innerbounds.right - BMP_TILESIZE;
		int y = innerbounds.top + (tip.txtHeight - BMP_TILESIZE) / 2;
		ge->DrawBitmap(&bmpDigits, x, y, RECT{ digitOffset, 0, digitOffset + BMP_TILESIZE, BMP_TILESIZE });
		ge->DrawRect(x, y, x + BMP_TILESIZE, y + BMP_TILESIZE);
	}
}

void DigitImage::ApplyBounds()
{
	GameEngine *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	const int txtWidth = tip.txtHeight;

	int x = innerbounds.right - BMP_TILESIZE - tip.spacing - txtWidth;
	int y = innerbounds.top;
	txtDigitToImage.SetBounds(x, y, txtWidth, tip.txtHeight);
	bmpDigits.SetTransparencyColor(COLOR{ 255, 255, 255 });
}

POINT DigitImage::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}
