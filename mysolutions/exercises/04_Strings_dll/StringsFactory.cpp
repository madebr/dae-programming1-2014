#include "StringsFactory.h"

#include "StringsHandsOn.h"
#include "StringLab.h"
#include "StringHome.h"

AbstractGame *StringsFactory::getAbstractGame(unsigned index)
{
	switch (index)
	{
	case 0:
		return new StringsHandsOn;
	case 1:
		return new StringLab;
	case 2:
		return new StringHome;
	default:
		return nullptr;
	}
}

unsigned StringsFactory::getNbGames() const
{
	return 3;
}

AGFactory *GetFactory()
{
	return new StringsFactory;
}
