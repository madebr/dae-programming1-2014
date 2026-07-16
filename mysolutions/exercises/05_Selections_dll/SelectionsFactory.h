#pragma once

#include <AbstractGameFactory.h>

#include "SelectionsApi.h"

class SELECTIONSDLL_API SelectionsFactory : public AGFactory
{
	virtual AbstractGame *getAbstractGame(unsigned index) override;
	virtual unsigned getNbGames() const override;
};

extern "C" {
SELECTIONSDLL_API AGFactory *GetFactory();
}
