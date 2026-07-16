#include "ObjectsFactory.h"

#include "ObjectsHandsOn.h"
#include "ObjectsLab1.h"
#include "ObjectsHome1.h"
#include "ObjectsAdd1.h"
#include "ObjectsAdd2.h"

AbstractGame *ObjectsFactory::getAbstractGame(unsigned index)
{
	switch (index)
	{
	case 0:
		return new ObjectsHandsOn;
	case 1:
		return new ObjectsLab1;
	case 2:
		return new ObjectsHome1;
	case 3:
		return new ObjectsAdd1;
	case 4:
		return new ObjectsAdd2;
	default:
		return nullptr;
	}
}

unsigned ObjectsFactory::getNbGames() const
{
	return 5;
}

AGFactory *GetFactory()
{
	return new ObjectsFactory;
}
