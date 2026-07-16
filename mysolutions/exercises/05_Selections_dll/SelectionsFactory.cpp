#include "SelectionsFactory.h"

#include "SelectionsHandsOn.h"
#include "SelectionsLab1.h"
#include "SelectionsHome1.h"
#include "SelectionsHome2.h"
#include "SelectionsAdd1.h"

AbstractGame *SelectionsFactory::getAbstractGame(unsigned index)
{
	switch (index)
	{
	case 0:
		return new SelectionsHandsOn;
	case 1:
		return new SelectionsLab1;
	case 2:
		return new SelectionsHome1;
	case 3:
		return new SelectionsHome2;
	case 4:
		return new SelectionsAdd1;
	default:
		return nullptr;
	}
}

unsigned SelectionsFactory::getNbGames() const
{
	return 5;
}

AGFactory *GetFactory()
{
	return new SelectionsFactory;
}
