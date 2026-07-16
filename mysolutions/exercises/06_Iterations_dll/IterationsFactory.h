#pragma once

#include <AbstractGameFactory.h>
#include "IterationsApi.h"

class ITERATIONSDLL_API IterationsFactory : public AGFactory
{
	virtual AbstractGame *getAbstractGame(unsigned index) override;
	virtual unsigned getNbGames() const override;
};

extern "C" {
ITERATIONSDLL_API AGFactory *GetFactory();
}
