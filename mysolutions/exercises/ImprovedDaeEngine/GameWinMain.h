#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "AbstractGameFactory.h"

typedef AGFactory *(*get_factory_ptr)();

typedef int(*main_entry_t)(HINSTANCE, HINSTANCE, PSTR, int, AGFactory *);

#include "ImprovedDaeEngine.h"

DAEDLL_API int Main(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow, AGFactory *factory);
