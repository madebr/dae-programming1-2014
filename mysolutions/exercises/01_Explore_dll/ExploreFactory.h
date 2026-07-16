#pragma once

#include <AbstractGameFactory.h>

#include "ExploreApi.h"

class EXPLOREDLL_API ExploreFactory : public AGFactory
{
	virtual AbstractGame *getAbstractGame(unsigned index) override;
	virtual unsigned getNbGames() const override;
};

extern "C" {
EXPLOREDLL_API AGFactory *GetFactory();
}
