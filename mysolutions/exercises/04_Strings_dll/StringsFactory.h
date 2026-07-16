#pragma once

#include <AbstractGameFactory.h>

#include "StringsApi.h"

class STRINGSSDLL_API StringsFactory : public AGFactory
{
	virtual AbstractGame *getAbstractGame(unsigned index) override;
	virtual unsigned getNbGames() const override;
};

extern "C" {
STRINGSSDLL_API AGFactory *GetFactory();
}
