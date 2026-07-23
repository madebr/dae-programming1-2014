#include "AbstractGameFactory.h"

AG_Iterator::AG_Iterator(AGFactory*parent, unsigned pos) : m_parent(parent), m_pos(pos)
{
}

AbstractGame *AG_Iterator::operator*()
{
	return static_cast<AGFactory *>(m_parent)->getAbstractGame(m_pos);
}

bool AG_Iterator::operator != (const AG_Iterator &lhs) const
{
	return (this->m_parent != lhs.m_parent) || (this->m_pos != lhs.m_pos);
}

AG_Iterator &AG_Iterator::operator++()
{
	m_pos++;
	return *this;
}

AG_Iterator AGFactory::begin()
{
	return AG_Iterator(this, static_cast<unsigned>(0));
}

AG_Iterator AGFactory::end()
{
	return AG_Iterator(this, getNbGames());
}

AGFactory::~AGFactory()
{
}

AGFactory * getAGFactory()
{
	return nullptr;
}
