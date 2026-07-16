#pragma once

#ifdef EXPLORE_EXPORT
#define EXPLOREDLL_API __declspec(dllexport)
#else
#define EXPLOREDLL_API __declspec(dllimport)
#endif
