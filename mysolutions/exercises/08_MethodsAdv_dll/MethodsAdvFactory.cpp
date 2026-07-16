#include "MethodsAdvFactory.h"

#include "MethodsAdvHandsOn.h"
#include "MethodsAdvLab1.h"
#include "MethodsAdvLab2.h"
#include "MethodsAdvHome1.h"
#include "MethodsAdvHome2.h"
#include "MethodsAdvAdd1.h"

AbstractGame *MethodsAdvFactory::getAbstractGame(unsigned index)
{
	switch (index)
	{
	case 0:
		return new MethodsAdvHandsOn;
	case 1:
		return new MethodsAdvLab1;
	case 2:
		return new MethodsAdvLab2;
	case 3:
		return new MethodsAdvHome1;
	case 4:
		return new MethodsAdvHome2;
	case 5:
		return new MethodsAdvAdd1;
	default:
		return nullptr;
	}
	return new MethodsAdvHandsOn;
}

unsigned MethodsAdvFactory::getNbGames() const
{
	return 6;
}

AGFactory *GetFactory()
{
	return new MethodsAdvFactory();
}
