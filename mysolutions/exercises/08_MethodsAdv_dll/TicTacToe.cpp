#include "TicTacToe.h"


TicTacToe::TicTacToe() : m_button()
{
	for (auto &col: m_field)
		for (auto &txt : col)
			txt = new TextBox();
}

TicTacToe::~TicTacToe()
{
	for (auto row : m_field)
		for (auto txt : row)
			delete txt;
}

void TicTacToe::ApplyBounds()
{
	auto tip = GetSizingTip();
	auto y = innerbounds.top;
	for (int yi = 0; yi < 3; yi++, y += tip.txtHeight)
		for (int xi = 0, x = innerbounds.left; xi < 3; xi++, x += tip.txtHeight)
			m_field[xi][yi]->SetBounds(x, y, tip.txtHeight, tip.txtHeight);

	y += tip.txtHeight;
	m_button.SetBounds(innerbounds.left, y, GetInnerBoundsWidth(), tip.txtHeight);
	m_button.SetText(String("Restart"));
}


#define C0_TXT(TXT) ((TXT)->GetText().At(0))
#define C0_TABXY(TAB, X, Y) C0_TXT((TAB)[X][Y])
#define C0_TABXY_IS(TAB, X, Y, C) (C0_TABXY(TAB, X, Y) == TCHAR(C))

#define CHECKROW(TAB, Y) (C0_TABXY_IS(TAB, 0, Y, 'o') \
		&& C0_TABXY_IS(TAB, 1, Y, 'x') \
		&& C0_TABXY_IS(TAB, 2, Y, 'o'))

#define CHECKCOL(TAB, X) (C0_TABXY_IS(TAB, X, 0, 'o') \
		&& C0_TABXY_IS(TAB, X, 1, 'x') \
		&& C0_TABXY_IS(TAB, X, 2, 'o'))

#define CHECKDIAG1(TAB) (C0_TABXY_IS(TAB, 0, 0, 'o') \
		&& C0_TABXY_IS(TAB, 1, 1, 'x') \
		&& C0_TABXY_IS(TAB, 2, 2, 'o'))

#define CHECKDIAG2(TAB) (C0_TABXY_IS(TAB, 0, 2, 'o') \
		&& C0_TABXY_IS(TAB, 1, 1, 'x') \
		&& C0_TABXY_IS(TAB, 2, 0, 'o'))


void TicTacToe::CheckOxO(TextBox *txt1, TextBox *txt2, TextBox *txt3)
{
	if ((txt1->GetText().At(0) == TCHAR('o'))
		&& (txt2->GetText().At(0) == TCHAR('x'))
		&& (txt3->GetText().At(0) == TCHAR('o')))
	{
		txt1->SetBackColor(GREEN);
		txt2->SetBackColor(GREEN);
		txt3->SetBackColor(GREEN);
		DisableAll();
	}
}

void TicTacToe::Tick(double deltaTime)
{
	//FIXME: C++ way is using iterators...
	bool toCheck = false;
	for (unsigned xi = 0; xi < 3; xi++)
	{
		auto col = m_field[xi];
		for (unsigned yi = 0; yi < 3; yi++)
			if (col[yi]->IsEntered())
			{
				toCheck = true;
				break;
			}
		if (toCheck)
			break;
	}

	if (toCheck)
	{
		for (unsigned i = 0; i < 3; ++i)
		{
			CheckOxO(m_field[i][0], m_field[i][1], m_field[i][2]);
			CheckOxO(m_field[0][i], m_field[1][i], m_field[2][i]);
		}
		CheckOxO(m_field[0][0], m_field[1][1], m_field[2][2]);
		CheckOxO(m_field[2][0], m_field[1][1], m_field[0][2]);
	}
	if (m_button.IsPressed())
		ClearEnableAll();
}

void TicTacToe::DisableAll()
{
	for (auto col : m_field)
		for (auto txt : col)
			txt->SetEnabled(false);
}

void TicTacToe::ClearEnableAll()
{

	for (auto col : m_field)
		for (auto txt : col)
		{
			txt->SetDefaultBackColor();
			txt->SetText(String());
			txt->SetEnabled(true);
		}
}

void TicTacToe::Draw(RECT r)
{
	auto *const ge = GameEngine::GetSingleton();
}

POINT TicTacToe::SizeHint(POINT sizehint)
{
	POINT res = GameWidget::SizeHint(sizehint);
	auto tip = GetSizingTip();

	res.x += std::max(static_cast<int>(String("Restart").DrawSize().x), 3 * tip.txtHeight);

	res.y += 5 * tip.txtHeight;

	return res;
}

POINT TicTacToe::Resizable()
{
	return POINT{ 0, 0 };
}
