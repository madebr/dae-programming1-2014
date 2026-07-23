#include "Control.h"

#include "Objects.h"

#include "ObjectsResource.h"

Control::Control()
	: m_buttons(nullptr)
	, state(CONTROLSTATE_NONE)
	, m_left(0)
	, m_top(0)
	, m_btnWidth(0)
	, m_btnHeight(0)
{
	updateButtonDimensions();
}

Control::~Control()
{
	this->SetState(CONTROLSTATE_NONE);
}

void Control::SetState(CONTROLSTATE newState) {
	if (this->state != newState) {
		delete[] m_buttons;
		m_buttons = nullptr;
	}
	this->state = newState;
}

void Control::Update(void) {
	switch (this->state)
	{
	case CONTROLSTATE_ALL:
		m_buttons = new Button[8];
		setButton(0, IDB_CONTROL_UP, IDB_CONTROL_UP);
		setButton(1, IDB_CONTROL_RIGHT, IDB_CONTROL_RIGHT);
		setButton(2, IDB_CONTROL_DOWN, IDB_CONTROL_DOWN);
		setButton(3, IDB_CONTROL_LEFT, IDB_CONTROL_LEFT);

		setButton(4, IDB_CONTROL_RIGHTUP, IDB_CONTROL_RIGHTUP);
		setButton(5, IDB_CONTROL_RIGHTDOWN, IDB_CONTROL_RIGHTDOWN);
		setButton(6, IDB_CONTROL_LEFTDOWN, IDB_CONTROL_LEFTDOWN);
		setButton(7, IDB_CONTROL_LEFTUP, IDB_CONTROL_LEFTUP);
		break;
	case CONTROLSTATE_LEFTRIGHT:
		m_buttons = new Button[2];
		setButton(0, IDB_CONTROL_LEFT, IDB_CONTROL_LEFT);
		setButton(1, IDB_CONTROL_RIGHT, IDB_CONTROL_RIGHT);
		break;
	case CONTROLSTATE_UPDOWN:
		m_buttons = new Button[2];
		setButton(0, IDB_CONTROL_UP, IDB_CONTROL_UP);
		setButton(2, IDB_CONTROL_DOWN, IDB_CONTROL_DOWN);
		break;
	}

	switch (this->state)
	{
	case CONTROLSTATE_ALL:
		setPos(0, m_left, m_top, 1, 0);
		setPos(1, m_left, m_top, 2, 1);
		setPos(2, m_left, m_top, 1, 2);
		setPos(3, m_left, m_top, 0, 1);
		setPos(4, m_left, m_top, 2, 0);
		setPos(5, m_left, m_top, 2, 2);
		setPos(6, m_left, m_top, 0, 2);
		setPos(7, m_left, m_top, 0, 0);
		break;
	case CONTROLSTATE_UPDOWN:
		setPos(0, m_left, m_top, 0, 0);
		setPos(1, m_left, m_top, 0, 1);
		break;
	case CONTROLSTATE_LEFTRIGHT:
		setPos(0, m_left, m_top, 0, 0);
		setPos(1, m_left, m_top, 1, 0);
		break;
	}
}

void Control::SetBounds(int left, int top)
{
	m_left = left;
	m_top = top;
}

void Control::setPos(int nb, int left, int top, int x, int y) {
	Button *btn = &this->m_buttons[nb];
	btn->SetBounds(left + x * m_btnWidth, top + y * m_btnHeight, m_btnWidth, m_btnHeight);
}

CONTROLDIRECTION Control::Clicked()
{
	switch (this->state) {
	case CONTROLSTATE_ALL:
		if (m_buttons[0].IsPressed())
			return UP;
		if (m_buttons[1].IsPressed())
			return RIGHT;
		if (m_buttons[2].IsPressed())
			return DOWN;
		if (m_buttons[3].IsPressed())
			return LEFT;
		if (m_buttons[4].IsPressed())
			return RIGHTUP;
		if (m_buttons[5].IsPressed())
			return RIGHTDOWN;
		if (m_buttons[6].IsPressed())
			return LEFTDOWN;
		if (m_buttons[7].IsPressed())
			return LEFTUP;
		break;
	case CONTROLSTATE_UPDOWN:
		if (m_buttons[0].IsPressed())
			return UP;
		if (m_buttons[1].IsPressed())
			return DOWN;
		break;
	case CONTROLSTATE_LEFTRIGHT:
		if (m_buttons[0].IsPressed())
			return LEFT;
		if (m_buttons[1].IsPressed())
			return RIGHT;
		break;
	}
	return NONE;
}

void Control::updateButtonDimensions(void)
{
	Bitmap bmp(GetObjectsHinstance(), IDB_CONTROL_UP);
	m_btnHeight = bmp.GetHeight();
	m_btnWidth = bmp.GetWidth();
}

void Control::setButton(unsigned id, unsigned resReleased, unsigned resPressed)
{
	Button *btn = &this->m_buttons[id];
	btn->SetReleasedBitmap(GetObjectsHinstance(), resReleased);
	btn->SetPressedBitmap(GetObjectsHinstance(), resPressed);
	btn->SetImageMode(true);
}
int Control::getHeight(void) const
{
	switch (this->state)
	{
	case CONTROLSTATE_ALL:
		return 3 * m_btnHeight;
	case CONTROLSTATE_UPDOWN:
		return 2 * m_btnHeight;
	case CONTROLSTATE_LEFTRIGHT:
		return m_btnHeight;
	default:
		return 0;
	}
}
int Control::getWidth(void) const
{
	switch (this->state)
	{
	case CONTROLSTATE_ALL:
		return 3 * m_btnWidth;
	case CONTROLSTATE_UPDOWN:
		return  m_btnWidth;
	case CONTROLSTATE_LEFTRIGHT:
		return 2 * m_btnWidth;
	default:
		return 0;
	}
}
