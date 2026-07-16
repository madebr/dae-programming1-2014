#include "IterationsFactory.h"
#include "IterationsHandsOn.h"
#include "IterationsLab1.h"
#include "IterationsLab2.h"
#include "IterationsHome1.h"
#include "IterationsHome2.h"
#include "IterationsAdd1.h"
#include "IterationsAdd2.h"

AbstractGame *IterationsFactory::getAbstractGame(unsigned index)
{
	switch (index)
	{
	case 0:
		return new IterationsHandsOn;
	case 1:
		return new IterationsLab1;
	case 2:
		return new IterationsLab2;
	case 3:
		return new IterationsHome1;
	case 4:
		return new IterationsHome2;
	case 5:
		return new IterationsAdd1;
	case 6:
		return new IterationsAdd2;
	default:
		return nullptr;
	}
}

unsigned IterationsFactory::getNbGames() const
{
	return 7;
}

AGFactory *GetFactory()
{
	return new IterationsFactory();
}
