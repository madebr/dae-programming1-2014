#pragma once

#include <AbstractGameFactory.h>

#include "MethodsAdvApi.h"

class METHODSADVDLL_API MethodsAdvFactory : public AGFactory
{
	virtual AbstractGame *getAbstractGame(unsigned index) override;
	virtual unsigned getNbGames() const override;
};

extern "C" {
METHODSADVDLL_API AGFactory *GetFactory();
}
