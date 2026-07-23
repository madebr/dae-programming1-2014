#pragma once

#include "ImprovedDaeEngine.h"

class AGFactory;
class AbstractGame;

class DAEDLL_API AG_Iterator {
public:
	AG_Iterator(AGFactory*parent, unsigned pos);
public:
	AbstractGame *operator*();
	bool operator!=(const AG_Iterator &lhs) const;
	AG_Iterator &operator++();
private:
	AGFactory *m_parent;
	unsigned m_pos;
};

class DAEDLL_API AGFactory
{
public:
	virtual ~AGFactory() = 0;
	virtual AbstractGame *getAbstractGame(unsigned index) = 0;
	virtual unsigned getNbGames() const = 0;
public:
	AG_Iterator begin();
	AG_Iterator end();
};


AGFactory * getAGFactory();
