#pragma once

#ifdef SELECTIONS_EXPORT
#define SELECTIONSDLL_API __declspec(dllexport)
#else
#define SELECTIONSDLL_API __declspec(dllimport)
#endif
