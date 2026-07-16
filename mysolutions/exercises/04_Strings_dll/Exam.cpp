#include "Exam.h"


Exam::Exam() : avg(-1), sum(0), nb(0), avgDirty(true), txtRes(LTBValType::LIMITDOUBLE), btnAvg()
{
}


Exam::~Exam()
{
}

void Exam::Tick(double deltaTime)
{
	if (txtRes.IsEntered())
	{
		String txt = txtRes.GetText();
		txtRes.SetText(String());
		if (txt.Length() > 0)
		{
			double res = txt.ToDouble();
			++nb;
			sum += res;
			btnAvg.SetEnabled(avgDirty = true);
		}
	}

	if (btnAvg.IsPressed())
	{
		avg = sum / nb;
		btnAvg.SetEnabled(avgDirty = false);
	}

}

void Exam::Draw(RECT r)
{
	GameEngine *const ge = GameEngine::GetSingleton();
	auto tip = GetSizingTip();

	int x = innerbounds.left, y = innerbounds.top + tip.spacing;

	ge->DrawString(String("Exam results"), x, y);
	String strExam = String("Total: ") + String(sum) + String(", # results: ") + String(nb);
	ge->DrawString(strExam, x, y += 2 * tip.dy);
	if (!avgDirty)
		ge->DrawString(String("Average ") + String(avg), x, y += tip.dy);
}


void Exam::ApplyBounds()
{
	auto tip = GetSizingTip();
	int width = GetInnerBoundsWidth();

	const int txtWidth = (width + tip.spacing) / 2;
	const int x1 = innerbounds.right - txtWidth, y1 = innerbounds.top;
	const int x2 = innerbounds.left, y2 = y1 + tip.txtHeight + tip.spacing;

	txtRes.SetBounds(x1, y1, txtWidth, tip.txtHeight);

	btnAvg.SetBounds(x2, y2, width, tip.txtHeight);
	btnAvg.SetText(String("Calculate average"));
	btnAvg.SetEnabled(false);
}

POINT Exam::SizeHint(POINT size)
{
	return GameWidget::SizeHint(size);
}