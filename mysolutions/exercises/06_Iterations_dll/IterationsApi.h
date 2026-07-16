#pragma once

#ifdef ITERATIONS_EXPORT
#define ITERATIONSDLL_API __declspec(dllexport)
#else
#define ITERATIONSDLL_API __declspec(dllimport)
#endif
