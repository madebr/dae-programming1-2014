#pragma once

#include <AbstractGameFactory.h>

#include "MethodsApi.h"

class METHODSDLL_API MethodsFactory : public AGFactory
{
	virtual AbstractGame *getAbstractGame(unsigned index) override;
	virtual unsigned getNbGames() const override;
};

extern "C" {
METHODSDLL_API AGFactory *GetFactory();
}
