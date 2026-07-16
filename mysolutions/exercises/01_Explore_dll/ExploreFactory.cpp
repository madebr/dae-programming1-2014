#include "ExploreFactory.h"

#include "ExploreHandsOn.h"
#include "DrawingLab.h"

AbstractGame *ExploreFactory::getAbstractGame(unsigned index)
{
	switch (index)
	{
	case 0:
		return new ExploreHandsOn;
	case 1:
		return new DrawingLab;
	default:
		return nullptr;
	}
}

unsigned ExploreFactory::getNbGames() const
{
	return 2;
}

AGFactory *GetFactory()
{
	return new ExploreFactory();
}
