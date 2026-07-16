#pragma once
#include "GameEngine.h"
#include <string>

typedef enum {
	UP = 0x1,
	RIGHT = 0x2,
	DOWN = 0x4,
	LEFT = 0x8,
	RIGHTUP = 0x1|0x2,
	RIGHTDOWN = 0x2|0x4,
	LEFTDOWN = 0x8|0x4,
	LEFTUP = 0x8|0x1,
	NONE = 0x0,
} CONTROLDIRECTION;

typedef enum {
	CONTROLSTATE_NONE,
	CONTROLSTATE_ALL,
	CONTROLSTATE_UPDOWN,
	CONTROLSTATE_LEFTRIGHT,
} CONTROLSTATE;

class Control
{
public:
	Control();
	virtual ~Control();
	void SetBounds(int, int);
	CONTROLDIRECTION Clicked(void);
	void SetState(CONTROLSTATE);
	int getHeight(void) const;
	int getWidth(void) const;
	void Update(void);
private:
	Button *m_buttons;
	CONTROLSTATE state;
	int m_left, m_top, m_btnWidth, m_btnHeight;
	void updateButtonDimensions(void);
	void setPos(int, int, int, int, int);
private:
	void setButton(unsigned id, unsigned resReleased, unsigned resPressed);
	Control(const Control &);
};
