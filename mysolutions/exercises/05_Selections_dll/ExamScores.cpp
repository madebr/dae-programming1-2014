#include "ExamScores.h"


ExamScores::ExamScores() : strScoresSoFar(), txtInput(LTBValType::LIMITINTEGER, String("Score")), total(0)
{
	for (int &v : arrScores)
		v = 0;
}


ExamScores::~ExamScores()
{
}

void ExamScores::ApplyBounds()
{
	auto tip = GetSizingTip();
	txtInput.SetBounds(innerbounds.left, innerbounds.top + tip.dy, GetInnerBoundsWidth(), tip.txtHeight);
}

void ExamScores::Tick(double deltaTime)
{
	if (txtInput.IsEntered()) {
		String str = txtInput.GetText();
		if (str.Compare(String("Score")))
			return;
		int i = str.ToInteger();
		bool bad = false;
		if (i < 0)
			bad = true;
		else if (i < 8)
			arrScores[7]++;
		else if (i < 10)
			arrScores[6]++;
		else if (i == 10)
			arrScores[5]++;
		else if (i < 13)
			arrScores[4]++;
		else if (i < 15)
			arrScores[3]++;
		else if (i == 15)
			arrScores[2]++;
		else if (i < 18)
			arrScores[1]++;
		else if (i < 21)
			arrScores[0]++;
		else
			bad = true;
		if (bad)
			txtInput.SetBackColor(COLOR(255, 0, 0));
		else
		{
			txtInput.SetDefaultBackColor();
			total += 1;
			strScoresSoFar += String(strScoresSoFar.Length() ? "," : "") + String(i);
			OutputDebugString(strScoresSoFar.C_str());
		}
	}
}

void ExamScores::Draw(RECT r)
{
	auto tip = GetSizingTip();
	auto *const ge = GameEngine::GetSingleton();
	int x = innerbounds.left, y = innerbounds.top + tip.spacing;
	int dy = tip.fontSize + tip.spacing;
	ge->DrawString(String("Exam scores"), innerbounds.left, y);
	ge->DrawString(String("A+ : ") + String(arrScores[0]), x, y += 2 * tip.dy);
	ge->DrawString(String("A  : ") + String(arrScores[1]), x, y += dy);
	ge->DrawString(String("B  : ") + String(arrScores[2]), x, y += dy);
	ge->DrawString(String("C  : ") + String(arrScores[3]), x, y += dy);
	ge->DrawString(String("D  : ") + String(arrScores[4]), x, y += dy);
	ge->DrawString(String("E  : ") + String(arrScores[5]), x, y += dy);
	ge->DrawString(String("FX : ") + String(arrScores[6]), x, y += dy);
	ge->DrawString(String("F  : ") + String(arrScores[7]), x, y += dy);

	ge->DrawString(String("     ") + String(total), x, y += dy);
	int yline = y - tip.spacing / 2;
	ge->DrawLine(innerbounds.left, yline, innerbounds.right, yline);
}

POINT ExamScores::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	res.x += 75;
	res.x = std::max(sizehint.x, res.x);

	auto tip = GetSizingTip();
	res.y += tip.spacing + tip.dy + tip.txtHeight + tip.spacing + 9 * (tip.fontSize + tip.spacing);
	res.y = std::max(res.y, sizehint.y);
	return res;
}
