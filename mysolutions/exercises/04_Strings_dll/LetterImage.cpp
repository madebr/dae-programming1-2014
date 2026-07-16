#include "LetterImage.h"

#include "StringsResource.h"

#include "Strings.h"

#define BMP_TILESIZE 25

LetterImage::LetterImage() : bmpLetters(GetStringsHinstance(), IDB_LETTERS), letterOffsetX(-1), letterOffsetY(-1), txtLetterToImage(LTBTxtType::LIMITALPHA)
{
}

LetterImage::~LetterImage()
{
}

void LetterImage::Tick(double deltaTime)
{
	if (txtLetterToImage.IsEntered())
	{
		String txt = txtLetterToImage.GetText();
		if (txt.Length() == 0)
		{
			letterOffsetX = -1;
			return;
		}
		const TCHAR c = txt.At(0);
		int val;
		if (c >= 'A' && c <= 'Z')
			val = c - 'A';
		else if (c >= 'a' && c <= 'z')
			val = c - 'a';
		else
		{
			letterOffsetX = -1;
			return;
		}
		ldiv_t div = ldiv(val, 6);
		letterOffsetX = short(div.rem * BMP_TILESIZE);
		letterOffsetY = short(div.quot * BMP_TILESIZE);
	}
}

void LetterImage::Draw(RECT r)
{
	GameEngine *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	int x = innerbounds.left, y = innerbounds.top + tip.spacing;
	ge->DrawString(String("Digit to letter"), x, y);
	if (letterOffsetX >= 0)
	{
		int x = innerbounds.right - BMP_TILESIZE;
		int y = innerbounds.top + (tip.txtHeight - BMP_TILESIZE) / 2;
		ge->DrawBitmap(&bmpLetters, x, y, RECT{ letterOffsetX, letterOffsetY, letterOffsetX + BMP_TILESIZE, letterOffsetY + BMP_TILESIZE });
		ge->DrawRect(x, y, x + BMP_TILESIZE, y + BMP_TILESIZE);
	}
}

void LetterImage::ApplyBounds()
{
	GameEngine *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();
	const int txtWidth = tip.txtHeight;

	int x = innerbounds.right - BMP_TILESIZE - tip.spacing - txtWidth;
	int y = innerbounds.top;
	txtLetterToImage.SetBounds(x, y, txtWidth, tip.txtHeight);
	bmpLetters.SetTransparencyColor(COLOR{ 255, 255, 255 });
}

POINT LetterImage::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}
