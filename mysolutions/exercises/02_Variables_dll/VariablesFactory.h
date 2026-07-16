#pragma once

#include <AbstractGameFactory.h>

#include "VariablesApi.h"

class VARIABLESDLL_API VariablesFactory : public AGFactory
{
	virtual AbstractGame *getAbstractGame(unsigned index) override;
	virtual unsigned getNbGames() const override;
};

extern "C" {
VARIABLESDLL_API AGFactory *GetFactory();
}
