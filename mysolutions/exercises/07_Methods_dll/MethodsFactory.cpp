#include "MethodsFactory.h"

#include "MethodsHandsOn.h"
#include "MethodsLab1.h"
#include "MethodsHome1.h"
#include "MethodsHome2.h"
#include "MethodsAdd1.h"
#include "MethodsAdd2.h"

AbstractGame *MethodsFactory::getAbstractGame(unsigned index)
{
	switch (index)
	{
	case 0:
		return new MethodsHandsOn;
	case 1:
		return new MethodsLab1;
	case 2:
		return new MethodsHome1;
	case 3:
		return new MethodsHome2;
	case 4:
		return new MethodsAdd1;
	case 5:
		return new MethodsAdd2;
	default:
		return nullptr;
	}
}

unsigned MethodsFactory::getNbGames() const
{
	return 6;
}

AGFactory *GetFactory()
{
	return new MethodsFactory();
}
