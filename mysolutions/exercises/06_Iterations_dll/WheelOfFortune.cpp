#include "WheelOfFortune.h"


WheelOfFortune::WheelOfFortune() :
InputWidget(300),
m_solution(pickSolution())
{
	auto tip = GetSizingTip();
	add_input(String("Letter"), LTBTxtType::LIMITLENGTH, String(), String(), 1, 2 * tip.fontSize);
	add_input(String("Grid"));
	add_input(String("Answer"));

	m_inputs[1].ltb->SetEnabled(false);
}

WheelOfFortune::~WheelOfFortune()
{
}

void WheelOfFortune::ApplyBounds()
{
	InputWidget::ApplyBounds();
	m_inputs[1].ltb->SetText(scrambleString(m_solution));

}

String WheelOfFortune::pickSolution()
{
	std::vector<const char *>library = {
		"poesjes",
		"zwemmen",
		"Isabelle A",
		"In de Keizer",
		"Job Van den Berghe"
	};
	return String(library[rand() % library.size()]);
}

String WheelOfFortune::scrambleString(String stringToScramble)
{
	String res;
	for (unsigned i = 0; i < stringToScramble.Length(); ++i)
	{
		TCHAR c = stringToScramble.At(i);
		if (c != ' ' && c != '\t')
			c = '#';
		res += String(c);
	}
	return res;
}

String WheelOfFortune::unscrambleCharacter(String scrambledString, TCHAR c, bool *found) const
{
	*found = false;
	String res;
	for (unsigned i = 0; i < m_solution.Length(); ++i)
	{
		if (tolower(m_solution.At(i)) == tolower(c))
		{
			*found = true;
			res += String(m_solution.At(i));
		}
		else if (tolower(m_solution.At(i)) == scrambledString.At(i))
			res += String(m_solution.At(i));
		else
			res += String(scrambledString.At(i));
	}
	return res;
}

void WheelOfFortune::Tick(double deltaTime)
{
	InputWidget::Tick(deltaTime);

	TextBox *const itb = m_inputs[0].ltb;
	TextBox *const stb = m_inputs[2].ltb;

	if (itb->IsEntered() || stb->IsEntered())
	{
		TextBox *const peek = m_inputs[1].ltb;
		String soFar = peek->GetText();

		if (itb->IsEntered())
		{
			bool found;
			soFar = unscrambleCharacter(soFar, itb->GetText().At(0), &found);
			itb->SetBackColor(found ? GREEN : RED);
			itb->SetText(String());
		}

		if (stb->IsEntered())
		{
			if (stb->GetText().ToLower().Compare(m_solution.ToLower()))
			{
				soFar = m_solution;
				stb->SetBackColor(GREEN);
			}
			else
				stb->SetBackColor(RED);
		}
		if (soFar.Compare(m_solution))
			peek->SetBackColor(GREEN);

		peek->SetText(soFar);
	}
}
