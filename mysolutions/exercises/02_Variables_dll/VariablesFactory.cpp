#include "VariablesFactory.h"

#include "VariablesHome1.h"
#include "VariablesHome2.h"
#include "VariablesAdd1.h"
#include "VariablesAdd2.h"
#include "VariablesAdd3.h"

AbstractGame *VariablesFactory::getAbstractGame(unsigned index)
{
	switch (index)
	{
	case 0:
		return new VariablesHome1;
	case 1:
		return new VariablesHome2;
	case 2:
		return new VariablesAdd1;
	case 3:
		return new VariablesAdd2;
	case 4:
		return new VariablesAdd3;
	default:
		return nullptr;
	}
}

unsigned VariablesFactory::getNbGames() const
{
	return 5;
}

AGFactory *GetFactory()
{
	return new VariablesFactory;
}
