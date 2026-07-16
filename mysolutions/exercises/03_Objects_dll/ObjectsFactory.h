#pragma once

#include <AbstractGameFactory.h>

#include "ObjectsApi.h"

class OBJECTSDLL_API ObjectsFactory : public AGFactory
{
	virtual AbstractGame *getAbstractGame(unsigned index) override;
	virtual unsigned getNbGames() const override;
};

extern "C" {
OBJECTSDLL_API AGFactory *GetFactory();
}
