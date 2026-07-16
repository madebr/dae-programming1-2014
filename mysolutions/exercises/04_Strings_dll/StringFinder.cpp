#include "StringFinder.h"

static const int whereWidth = 250;

StringFinder::StringFinder() : GameWidget(), txtInput(), txtWhat(LTBTxtType::LIMITLENGTH, String('e'), String(), 1), length(0), firstPos(666), lastPos(666), what()
{
}


StringFinder::~StringFinder()
{
}

void StringFinder::ApplyBounds()
{
	auto tip = GetSizingTip();

	const int txtWhatWidth = tip.txtHeight;
	const int width = GetInnerBoundsWidth();

	txtInput.SetBounds(innerbounds.left, innerbounds.top, width - txtWhatWidth - tip.spacing, tip.txtHeight);
	txtWhat.SetBounds(innerbounds.right - txtWhatWidth, innerbounds.top, txtWhatWidth, tip.txtHeight);

	txtInput.SetText(String());
	//txtWhat.SetText(String('e'));
	forceTick();
}

void StringFinder::forceTick()
{
	String txt = txtInput.GetText();
	what = txtWhat.GetText();
	length = txt.Length();
	firstPos = txt.Find(what);
	lastPos = txt.Rfind(what);
}

void StringFinder::Tick(double deltaTime)
{
	if (txtInput.IsEntered() || txtWhat.IsEntered()) {
		forceTick();
	}
}

void StringFinder::Draw(RECT r)
{
	auto tip = GetSizingTip();
	auto const ge = GameEngine::GetSingleton();

	int x = innerbounds.left, y = innerbounds.top + tip.spacing;

	ge->DrawString(String("Length:") + String(length), x, y += tip.dy);
	ge->DrawString(String("Index first ") + what + String(": ") + String(firstPos), x, y += tip.dy);
	ge->DrawString(String("Index Last ") + what + String(": ") + String(lastPos), x, y += tip.dy);
}

POINT StringFinder::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}